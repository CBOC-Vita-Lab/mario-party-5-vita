# French resource preparation (in progress)

These tools use locally extracted GameCube resources; do not commit their
outputs. `DolphinTool extract` can extract `files/` and `sys/` from a disc.

`prepare_messages.py USA_ENG EU_ENG EU_FRA OUTPUT --mapping reviewed_gp5e_gp5p.json`
builds a USA-indexed archive only after every mapping is resolved. The reviewed
mapping file is tied to the exact source files by SHA-256. The converter also
checks insertion arguments and refuses to write an archive if mappings or
runtime-supplied arguments are missing. The USA runtime now converts Decathlon
distance displays to metres for French and supplies additional parameters for
some French board messages. These runtime changes still need gameplay testing.
The mapping corrects a colour control code in one European Story Mode message:
the third speaker in `StoryOpeningSeq4Exec` is blue, as in the USA message.

`merge_archive.py USA_WIN EU_WIN OUTPUT --entry 0:0` creates a copy of the USA
window archive with the European font entry. The game also needs the European
glyph-width table, which can be extracted from the user's own European DOL with
`extract_font_widths.py EU_MAIN_DOL OUTPUT`. Neither generated file is wired
into the runtime yet.

`prepare_mode_graphics.py USA_DATA EU_DATA OUTPUT_DATA` prepares seven mode
archives. It checks that each replaced USA entry matches its European English
counterpart, and fails without producing output if a mapping is uncertain.
`prepare_extra_graphics.py USA_DATA EU_DATA OUTPUT_DATA` prepares the pause and
capsule archives, checking the reordered and split regional layouts. Board,
result, and other graphics still need integration.

`prepare_gamemes.py USA_GAMEMES EU_GAMEMES OUTPUT` adds the French practice
and record graphics in the slots used by the USA runtime. Other regional
graphics in this archive still need review.

Run structural tests with `python -m unittest discover -s port/tools/french`.
