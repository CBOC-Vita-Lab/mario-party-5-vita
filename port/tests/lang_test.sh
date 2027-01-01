#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
temp=$(mktemp -d)
trap 'rm -rf "$temp"' EXIT
if [ "$#" -eq 1 ]; then
    cp -R "$1" "$temp/pack"
else
    python3 - "$root/vita/src/vita_french_assets.inc" "$temp/pack" <<'PY'
import re
import sys
from pathlib import Path

source, pack = map(Path, sys.argv[1:])
listing = ['MP5-FR-1']
for name in re.findall(r'MP5_FRENCH_ASSET\("([^"]+)"\)', source.read_text()):
    file = pack / name
    file.parent.mkdir(exist_ok=True, parents=True)
    file.write_bytes(bytes(12))
    listing.append(f'{name} 12')
(pack / 'files.txt').write_bytes(('\n'.join(listing) + '\n').encode('ascii'))
(pack / 'fontwidth.bin').write_bytes(bytes([12]) * 304)
PY
fi
${CC:-gcc} ${CFLAGS:-} -std=gnu11 -Wall -Wextra '-DMP5_FRENCH_ROOT="fr"' \
    -I"$root/vita/src" -I"$root/config" -I"$root/include" \
    "$root/tests/lang_test.c" "$root/vita/src/vita_lang.c" "$root/config/mp5_settings.c" \
    "$root/config/mp5_msgfix.c" -o "$temp/lang_test"
(cd "$temp" && ./lang_test enable && ./lang_test french && ./lang_test english)
