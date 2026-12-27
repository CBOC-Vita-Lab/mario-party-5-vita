#!/bin/bash
# sync committed decomp module state (vita-port) into this tree, probe which modules are complete, regenerate the module list.
# see sync_modules.py for details.  Options: --no-sync --no-probe --only M,M --jobs N --force --reprobe
exec python3 "$(dirname "$0")/sync_modules.py" "$@"
