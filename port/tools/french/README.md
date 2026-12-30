# French resource preparation (in progress)

These tools use locally extracted GameCube resources; do not commit their
outputs. `DolphinTool extract` can extract `files/` and `sys/` from a disc.

`prepare_messages.py USA_ENG EU_ENG EU_FRA OUTPUT --mapping reviewed_gp5e_gp5p.json`
builds a USA-indexed archive only after every mapping is resolved. The reviewed
mapping file is tied to the exact source files by SHA-256. Three Decathlon
measurement strings still need a verified conversion from the USA runtime's
units. The converter refuses to create an incomplete output. The mapping also
corrects a colour control code in one European Story Mode message: the third
speaker in `StoryOpeningSeq4Exec` is blue, as in the USA message.

`merge_archive.py USA_WIN EU_WIN OUTPUT --entry 0:0` creates a copy of the USA
window archive with the European font entry. The game also needs the European
glyph-width table, which can be extracted from the user's own European DOL with
`extract_font_widths.py EU_MAIN_DOL OUTPUT`. Neither generated file is wired
into the runtime yet.

Run structural tests with `python -m unittest discover -s port/tools/french`.
