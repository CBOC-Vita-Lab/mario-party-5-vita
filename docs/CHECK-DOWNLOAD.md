# Check The Download

Extract the **whole install ZIP** into a new folder on your computer. Leave the `.vpk` as it is. `SHA256SUMS` lists every file in the ZIP.

## With Python 3

Open Terminal or PowerShell in the extracted folder:

```sh
python3 tools/check-files.py        # macOS or Linux
py -3 tools\check-files.py          # Windows
```

`PASS` means every file matches. The checker only reads the files: it doesn't go online or change anything. If a file is missing or changed, download the ZIP again.

## Without Python

Compare the VPK with its line in `SHA256SUMS`:

| Computer | Command, from the extracted folder |
|---|---|
| Windows PowerShell | `Get-FileHash -Algorithm SHA256 Mario-Party-5-Vita.vpk` |
| macOS Terminal | `shasum -a 256 Mario-Party-5-Vita.vpk` |
| Linux Terminal | `sha256sum Mario-Party-5-Vita.vpk` |

This checks the download, not your game file.
