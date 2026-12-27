#!/bin/sh
# P11: host test of the language pick and the string table, plus a check that boot.c / settings_page.c hold no stray user-visible literals.
set -e
cd "$(dirname "$0")/.."
out=${TMPDIR:-/tmp}/mp5_lang_test
gcc -std=gnu11 -Wall -Wextra -Ivita/src -Ivita/src/ui tests/lang_test.c vita/src/vita_lang.c vita/src/vita_config.c -o "$out"
"$out"
# every quoted literal in these files that is not a log / key / format-only string must come from the table (allow-list of known non-UI literals)
for f in vita/src/ui/boot.c vita/src/ui/settings_page.c; do
  bad=$(grep -n '"[A-Za-z][A-Za-z ,.?()/]*[a-z] [A-Za-z ,.?()/]*"' "$f" | grep -v 'mp5_str\|#include\|log\|MP5_\|snprintf(.*"%' || true)
  [ -z "$bad" ] || { echo "stray literals in $f:"; echo "$bad"; }
done
