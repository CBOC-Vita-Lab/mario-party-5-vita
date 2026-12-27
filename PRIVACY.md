# Privacy

**The game only connects to the internet when you use Online.** Solo play, couch play, Same Wi-Fi and Nearby never contact our server. Nothing is sold, and there is no advertising.

This page covers the community server `mp5.psvita.dev`. The game's connection to it is encrypted (HTTPS).

## What The Server Keeps

- **Your account:** the name you choose, your connect code, a region, and whether you use Relay Only. The key that signs you in stays on your Vita; the server only keeps a fingerprint of it that can't be turned back into the key. We never ask for your email, real name or Sony account.
- **Friends:** your friends list, the players you blocked or muted, and recent invites and calls.
- **Open rooms:** who is in the room, its code and mode, the host, and the connection details. This is deleted about 30 seconds after the room closes.
- **Party results, without names:** things like the board, the number of turns, and whether the connection held. There are no rankings.
- **Connection quality, without names:** how long parties last, their delay and lost data, for up to 90 days.
- **Reports you send from the Online menu:** up to 3 a day, kept for 30 days. After that, only a daily count is left. They're linked to your account so that deleting the account removes them too.

Friends and players in your room can see your name and connect code. There is no text or voice chat.

## Your Internet Address

- **Other players:** in a direct connection, the other consoles in your room can see your internet (IP) address, as in any game that connects players directly. Turn on **Relay Only** in **Online Settings** to hide it from them.
- **Our server:** it holds your address while you're in a room and deletes it when you leave. Your address isn't written into reports or permanent logs. To stop abuse, the server also uses a scrambled form of it that changes every day.
- **The relay:** it passes your button presses along but can't read them.
- **Our host:** the server runs on Cloudflare, which handles normal connection data to deliver it.

## Same Wi-Fi And Nearby

These stay between the consoles. Other devices close by or on your network can see that a room is open, and its name. The game data itself is encrypted.

Until you set **Online Name** in **Online Settings**, your player and room name here is your Vita's user name, and the people you play with can see it. Online never uses it: there, others only see the online name you chose.

## Problem Reports

**Nothing is ever sent automatically.** A report you make in **Settings > About**, or on the freeze or crash screen, is saved on your memory card in `ux0:data/mp5/reports/`. **Version 1.0 doesn't upload these reports.** You can read them, share them yourself, or delete them. The game keeps the newest 8.

A report holds:

- the end of the game's log and of the last crash log;
- the game version, your settings, the console's speed, and where you were in the game;
- your player name and your note.

It doesn't hold your email, real name, Sony account, saves, disc contents or screenshots. The game also removes anything that looks like an internet address, an email address or a sign-in key. Do have a quick look before you post one in public.

The **Online** menu has its own **Report a Problem**. That one goes to the server, and only when you choose **Send**.

## Deleting Your Data

- **On the server:** pick **Delete Online Account** in **Online Settings**. It removes your account, friends and reports, and the key on your Vita. Accounts that never played are removed after 180 days.
- **On your Vita:** everything is in `ux0:data/mp5/`. Deleting that folder removes your saves too, so back them up first.

The server is run by CBOC-Vita as a hobby, and may change or close. Changes to this page are listed in [What's New](CHANGELOG.md).
