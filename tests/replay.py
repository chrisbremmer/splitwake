"""Run three cold boots with no save files. Compare real frames with captured pixels."""
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path

from PIL import Image
from pyboy import PyBoy

ROOT = Path(__file__).resolve().parents[1]


def main():
    artifact = json.loads((ROOT / "cabinet.json").read_bytes())["builds"][0]
    rom = (ROOT / artifact["rom"]).read_bytes()
    if sha256(rom).hexdigest() != artifact["sha256"]:
        raise ValueError("Unexpected ROM")
    routes = json.loads((ROOT / "tests/traces.json").read_bytes())
    expected = json.loads((ROOT / "tests/keyframes.json").read_bytes())
    for name in ("progress", "setback", "retry"):
        frames = expected[name]
        hits = 0
        gb = PyBoy(BytesIO(rom), window="null", sound_emulated=True, log_level="ERROR")
        try:
            gb.set_emulation_speed(0)
            held = set()
            count = 0
            for buttons, duration in routes[name]:
                keys = set(buttons.split("+")) if buttons else set()
                if not 1 <= duration <= 1500 or count + duration > 1500:
                    raise ValueError("Invalid input duration")
                for button in ("a","b","select","start","right","left","up","down"):
                    if button in keys - held:
                        gb.button_press(button)
                    elif button in held - keys:
                        gb.button_release(button)
                held = keys
                for _ in range(duration):
                    if not gb.tick(1, True, True):
                        raise RuntimeError("Emulator stopped")
                    count += 1
                    if str(count) in frames:
                        image = gb.screen.image.convert("RGB")
                        with Image.open(ROOT / "cabinet/screenshots" / frames[str(count)]) as reference:
                            if image.tobytes() != reference.convert("RGB").tobytes():
                                raise AssertionError(f"{name} changed at frame {count}")
                        hits += 1
            if not hits or hits != len(frames):
                raise AssertionError("Missing expected frames")
            print(f"{name} passed ({hits} checkpoints, {count} frames)")
        finally:
            gb.stop(save=False)


if __name__ == "__main__":
    main()
