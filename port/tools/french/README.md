# French game data on PS Vita

The French release uses the original European localization with the USA-native executable. The VPK uses the original `MP5V00001` title ID and loads saved games from the usual `ux0:data/mp5/save/` directory.

1. Install `Mario-Party-5-Vita-FR.vpk` with VitaShell.
2. Keep your **USA GP5E01 revision 0** image or extracted game folder in the normal location under `ux0:data/mp5/`.
3. On your computer, use Python 3.11 or later and DolphinTool from your Dolphin installation to prepare an `fr` folder from your **USA GP5E01 revision 0** and **Europe GP5P01 revision 0** discs.

   ```text
   python port/tools/french/prepare_french.py "USA.rvz" "Europe.rvz" fr --dolphin-tool "C:/path/to/DolphinTool.exe"
   ```

   You can also pass extracted discs with `sys/boot.bin` and `files/`. The European folder needs `sys/main.dol` for the font widths. Image inputs are checked by ID and revision. DolphinTool extracts the European disc to a temporary folder to access `sys/main.dol`, so allow roughly 1.5 GB of free space next to the output. The tool removes its temporary files. Running it again verifies an identical installation. If an output already exists with different contents, choose a new destination.

4. Copy the prepared `fr` folder to `ux0:data/mp5/fr/`. The `files.txt` manifest should be directly inside it. Keep the prepared files with your discs. The program reads them from the memory card.
5. Open **Vita Settings → Game → Language**, select **Français**, and save and restart. Hold **SELECT + START** while launching to open Vita Settings before the game starts. English is the default. If a French file is missing or the size check fails, the startup screen identifies the file and offers **Continue in English** for that session.

The language choice is stored in `ux0:data/mp5/config.ini` and applied for the whole process. The existing save encoding, region and checksum are used in both languages. The Vita port's own settings, diagnostics and online interface use its English UI table.

## Resource layout

The preparation tool maps the European French message archive to the USA message IDs and checks the original message payloads and insertion arguments. It preserves the official text and control bytes. The French font, glyph widths, menu graphics, instruction font and keyboards come from the PAL disc. Archive entry substitutions are limited to reviewed USA-to-European pairs. The two main sound banks have identical hashes across the supplied releases. The 60 Hz USA runtime and USA video files are used in both languages.

To run the converter tests, use `python -m unittest discover -s port/tools/french`. To check language persistence and assets on a host with GCC, use `sh port/tests/lang_test.sh /path/to/fr`.
