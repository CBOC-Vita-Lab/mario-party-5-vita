# Known Issues

This is the first release, and a few things are still being worked on. If you hit something that isn't here, please [open an issue](../../issues). Tell us what you were doing, whether you play on a Vita or a PS TV, and whether you use PSVshellPlus and CapUnlocker. Adding `ux0:data/mp5/log.txt` helps a lot; look through it for anything personal first, and never attach game files.

## Performance

- **Short dips can happen.** Our tests ran at 60 fps, but they can't cover every moment of a long party. The busiest minigames have the least room to spare.
- **Heavy scenes look less smooth.** When there's too much to draw, the game leaves out some pictures to keep its speed up.
- **First visits can hitch.** A new effect may look plainer, or cause a short pause, the first time you see it. After that it's saved on your memory card.
- **The plugins are optional.** In our tests without the extra speed they give, the game still ran at full speed, but the busiest minigames left out more pictures.

## Picture

- **Some screens stay 4:3 in the middle.** File select, minigame instructions, party setup and results keep their panels in the centre, with a widened background.
- **Movies are cropped a little by default** to fill the screen. Choose **Fit (blurred)** under Settings > Picture to see the whole picture.
- **Instruction videos show GameCube buttons.** They're recordings on your disc, so they can't change.

## Gameplay

- **USA version only.** Other regions aren't supported, and the game is in English.
- **A brand-new save** may show the game's memory card message once before it saves normally.

## Multiplayer

- **Playing between consoles is a beta.** Same Wi-Fi, Nearby and Online have been tested mostly on a PC, not between many real consoles. A party may fail to start, drop someone or end early. Playing on one console isn't affected.
- **Less tested on one console too:** PS TV, extra controllers and vibration. Reports are very welcome.
- **Everyone needs the same version** of the port, and the same USA disc.
- **Consoles can drift apart.** If the game notices, it lines everyone up again at the start of the next turn. You may lose what happened on your own console since then.
- **Rejoining can fail** on a poor connection, and may end the party for the others too.
- **Nearby** is for handheld Vitas only.
- **Online depends on a community server.** If the server is down, full for the day or being worked on, Online won't be available. Every other way to play works without it.

## Install

- **Extracted folders:** copy the whole folder. The game checks at the start that no file is missing or cut short. A disc image is safer.
- **Not supported:** Wii discs, WBFS, WIA files saved with "purge" compression, and CISO files made for PSP or PS2.
- **Clock profile:** if you set **Clock Speed** to **System**, the profile the game made earlier stays behind. Delete `ur0:data/PSVshell/profiles/MP5V00001` to remove it.

## If Something Goes Wrong

- **The game won't start:** hold **L + R** while it launches. This **Safe Start** turns the speed-ups and extras off for one start. It also happens by itself after a failed start.
- **The game froze:** hold **L + R + Select** for 3 seconds (**L1 + R1 + Select** on a PS TV). You can then close the game or save a problem report.
- **A setting made things worse:** hold **Select + Start** while the game launches to open Settings first, then choose **Reset to Defaults**.
- **Still stuck?** The [install guide](INSTALL.md#if-it-doesnt-start) goes through the start-up messages.
