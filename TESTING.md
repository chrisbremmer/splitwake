# Verification

Verified matching GBDK builds and controller replays in PyBoy and the Cabinet core.

Expected SHA-256 is `c122b1ce4f9acaf7b7fa36bb50e60063c6f9254019bb15ee63a4f58269ceb26d`.

The progress, setback and retry routes start from power-on with PyBoy 2.7.0. Each pair in tests/traces.json contains held buttons and a frame count. An empty button string represents idle input. The check compares rendered RGB pixels against the captured frames listed in tests/keyframes.json. A changed ROM needs fresh evidence. Physical cartridge boot, controls and sound have not been tested.

The cover is original promotional artwork. Screenshots show frames rendered by the recorded controller replays.
