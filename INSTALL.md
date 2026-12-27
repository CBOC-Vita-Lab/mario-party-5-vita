# Install Guide

Everything here happens on your Vita. You only need a computer to copy two files over.

## What You Need

- **A PS Vita or PS TV with custom firmware** (HENkaku or Ensō) and **VitaShell**.
- **Enable Unsafe Homebrew** turned on, in Settings > HENkaku Settings. The game needs it to prepare its graphics and set its speed.
- **Your own copy of Mario Party 5**, GameCube, USA (`GP5E01`), dumped as a disc image or an extracted folder.
- **`libshacccg.suprx`** in `ur0:data/`. This is Sony's shader compiler, taken from your own console, and many homebrew-ready Vitas already have it. Without it, parts of the picture can be missing.
- **Free space:** about 1.5 GB for a plain ISO, or about 0.9 GB for an RVZ.

## 1. Copy the files

Connect your Vita to your computer with VitaShell: press **Select** to start its USB or FTP connection.

1. Copy `Mario-Party-5-Vita.vpk` to any folder on the Vita. Don't unzip it.
2. Make the folder `ux0:data/mp5/` and copy your disc image into it. **The file name doesn't matter:** the game looks inside each file to find the right one.

You can also copy the files to the memory card or USB storage in another way, if that's easier for you.

## 2. Install the VPK

Find the VPK in VitaShell and press **Cross** to install it. VitaShell asks you to confirm extended permissions; that's expected.

## 3. Start the game

Start **Mario Party 5** from the LiveArea. It checks your disc image, the shader compiler, your save folder and the speed plugins, and tells you if something is missing.

- **It may restart once.** With PSVshellPlus installed, the game writes its speed profile on the first start and restarts by itself.
- **It gets its looks from your disc.** The first time you reach the title screen, the game makes a loading screen and LiveArea from it, which takes about five seconds. The round icon on the home screen follows after you restart the Vita.
- **New effects take a moment.** The first time you visit a scene, the Vita may need to prepare something. It's then saved for next time.

## Disc Formats

| Format | Ending | Good to know |
|---|---|---|
| ISO or GCM | `.iso`, `.gcm` | Plain image, about 1.4 GB. The best choice for loading speed |
| RVZ | `.rvz` | Dolphin's smaller format, about 0.9 GB. Fast with Dolphin's normal settings (Zstandard) |
| WIA | `.wia` | Works, except when saved with "purge" compression |
| CISO | `.ciso` | GameCube CISO only |
| GCZ | `.gcz` | Dolphin's older format. Slower |
| NKit | `.nkit.iso` | Works as it is |
| Extracted folder | `sys` and `files` | From Dolphin's "Extract Entire Disc". Put both folders in `ux0:data/mp5/game/` |

**Using a slower format?** For GCZ, and for RVZ or WIA made with LZMA, LZMA2 or bzip2, the game offers to make a plain ISO for you, right on the Vita. You need about 1.5 GB of free space. You can stop with **Circle** and carry on later, and the game asks before it deletes anything. If you say no, you can still do it later in Settings > About.

## Where The Game Looks

The game uses the first Mario Party 5 (USA) disc it finds, in this order:

1. `ux0:data/mp5/`, including the folders inside it
2. `ux0:data/`
3. `ux0:download/`
4. `uma0:data/mp5/` and `imc0:data/mp5/`

**On a PS TV,** or with USB or SD storage, you can put the disc image in `uma0:data/mp5/`. An extracted folder goes in `uma0:data/mp5/game/`. Saves and settings always stay in `ux0:data/mp5/`.

## Optional: More Speed

Two free community plugins help a lot. They aren't included, and the game starts without them.

- **PSVshellPlus** gives the game faster clock speeds (500 MHz). The game sets up its own profile.
- **CapUnlocker** unlocks the Vita's fourth processor core, which the game uses for sound and movies.

If one is missing, the game tells you at the start. Press **Cross** to exit and install it, or **Circle** to play anyway. If you choose to play anyway, it won't ask again. You can turn the check back on in Settings > Speed.

For extra controllers on a handheld Vita, see [Controls](CONTROLS.md#more-players-on-one-console).

## Your Save File

- **Where it is:** `ux0:data/mp5/save/slotA/MARIPA5.gci`. All three of the game's files are in it.
- **Backing up:** close the game, then copy that file somewhere safe. Deleting the game's bubble doesn't delete your save.
- **Moving a save from Dolphin or a real memory card (USA):** name it `MARIPA5.gci` and put it in the same folder in place of the old one. Delete `MARIPA5.gci.bak` too, so the older save can't come back.
- **Built-in protection:** the previous save is kept as `MARIPA5.gci.bak`. If the newest save is damaged, the game tells you before it goes back to that copy; choose Exit there and nothing is changed.

## Updating

Install the new VPK over the old one. Your disc image, saves and settings stay put.

## Uninstalling

Delete the bubble, then delete `ux0:data/mp5/`. **That folder holds your saves and your online account,** so back up your save first if you want to keep it. If you used PSVshellPlus, you can also delete `ur0:data/PSVshell/profiles/MP5V00001`.

## If It Doesn't Start

| The game says | What to do |
|---|---|
| **Game disc image not found** | Check that your disc image is in `ux0:data/mp5/` |
| **This is not Mario Party 5 (USA)** | You need the USA version. Its game ID is `GP5E01` |
| **The save data cannot be read** | The memory card does not answer. Check that the card or its adapter sits well, then choose Try again. Nothing was changed |
| **The game folder is not complete** | Copy the extracted folder again and wait until the transfer finishes |
| **The disc image is not complete** or **is damaged** | Copy the file again and wait until the transfer finishes |
| **A graphics file is missing** | Put `libshacccg.suprx` in `ur0:data/` |
| **PSVshellPlus** or **CapUnlocker is missing** | See [More Speed](#optional-more-speed), or press **Circle** to play anyway |
| **Save data problem** | Free some space on the memory card and check that it isn't locked |

**Nothing happens, or it closes?** Hold **L + R** while the game launches. This **Safe Start** turns the speed-ups and extras off for one start. It also happens by itself after a failed start.

**Still stuck?** Have a look at [Known Issues](KNOWN-ISSUES.md).
