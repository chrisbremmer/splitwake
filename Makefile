PYTHON ?= python3
export PYTHON
.PHONY: all check validate
all:
	"$(PYTHON)" tools/rebuild.py
check: all
	"$(PYTHON)" tests/replay.py
validate: all
	"$(PYTHON)" tools/check.py --strict
