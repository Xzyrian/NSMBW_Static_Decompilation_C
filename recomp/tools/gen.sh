#!/bin/sh
# Generate out/ (the recompiled C) from orig/ + linked/. Skipped when none of the inputs changed
# since the last run.
set -e
cd "$(dirname "$0")/.."
python3 tools/prepare_game_code.py   # orig/ and linked/ from the extracted disc, once
mkdir -p out
stamp=$(cat tools/recomp.py runtime/hle_funcs.txt orig/main.dol linked/manifest.json linked/*NP.bin \
        config/symbols.txt config/d_*NP/symbols.txt 2>/dev/null | md5sum | cut -c1-32)
if [ -f out/.gen_stamp ] && [ "$(cat out/.gen_stamp)" = "$stamp" ]; then exit 0; fi
python3 tools/recomp.py | grep -E "functions:|WARNING"
echo "$stamp" > out/.gen_stamp
