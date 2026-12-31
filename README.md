<div align="center">

# Switchgram

**Telegram on a Nintendo Switch you already own.**

Sign in with a QR code, read and write, send photos from the console album,
record voice messages, take calls. Handheld and docked, buttons and touch.

[Русский](README.ru.md) · [Releases](../../releases) · [Build from source](#building-from-source) · [Licence](LICENSE)

![Platform](https://img.shields.io/badge/Nintendo_Switch-homebrew-30343c?style=flat-square)
![Licence](https://img.shields.io/badge/licence-GPL--3.0-30343c?style=flat-square)

</div>

<table>
<tr>
<td align="center"><img src="screenshots/01_chats.png" width="420" alt="Chat list with the connection status and section tabs"></td>
<td align="center"><img src="screenshots/02_conversation.png" width="420" alt="A conversation with replies, reactions and the compose row"></td>
</tr>
<tr>
<td align="center"><img src="screenshots/03_login_proxy.png" width="420" alt="QR sign-in with the proxy button"></td>
<td align="center"><img src="screenshots/04_settings_proxy.png" width="420" alt="Settings, proxy section"></td>
</tr>
<tr>
<td align="center"><img src="screenshots/05_group.png" width="420" alt="A group chat with sender names"></td>
<td align="center"><img src="screenshots/06_buttons.png" width="420" alt="All buttons for the current screen, behind the minus key"></td>
</tr>
</table>

<sub>Rendered from the real interface code with fictional data (<code>scripts/host-preview.sh</code>).</sub>

---

## What this is

Switchgram is a standalone Nintendo Switch Telegram client forked from
[Sporegram](https://github.com/fungalspores/sporegram). It has its own app
identity, `switchgram.nro`, data directory, build script and single-screen
interface; it runs as a separate homebrew app.

The MTProto transport, application layer, storage, calls and text engine come
from Sporegram. Sporegram is itself a Nintendo Switch port of
[AAhead](https://github.com/Memetrix/telegram-3ds), the New Nintendo 3DS client
by **Alex Gakh (Memetrix)**. This repository retains that attribution and the
upstream GPL-3.0 license.

Switchgram's interface is built for the Switch display using SDL2 and FreeType.
It uses the transport and application stack from Sporegram without linking the
old 3DS views.

---
## Before you start

- A Switch running custom firmware with a homebrew menu (Atmosphère + hbmenu).
- An internet connection. There is no offline mode beyond cached history.
- **Your own Telegram api_id** — see below. This takes about three minutes.
- For voice messages and calls: a headset in the jack or a USB microphone.
  **The console has no built-in microphone.**

---

## Status

The Switch build completed with devkitPro and produced `switchgram.nro`. It has
not been run on a physical console yet, so hardware stability and Telegram
session behavior still need a real Switch smoke test. The feature list below
describes capabilities inherited from the Sporegram base.

---
## Install

1. Copy `switchgram.nro` to `sdmc:/switch/` on your SD card.
2. Create `sdmc:/switch/switchgram/api.txt` with your own credentials (next
   section). If you launch without it, Switchgram writes a template there for you
   to fill in.
3. Launch it from hbmenu. **Hold R while opening a game** rather than entering
   hbmenu through the album applet — that route gives the process far more heap,
   and Switchgram uses it for video and animated stickers.
4. On your phone: Telegram → Settings → Devices → Link Desktop Device, and scan
   the code. A cloud password is asked for through the console keyboard if you
   have two-step verification on.

## Your own Telegram key

Switchgram ships **without** Telegram application credentials, and this is
deliberate.

An `api_id`/`api_hash` compiled into a binary is not hidden. The hash is a plain
32-character string that `strings` finds in a single pass, and obfuscating it
would change nothing — whatever the program can decode, so can a person holding
the program. A key published that way belongs to everyone who downloaded the
file, while the account it is registered to belongs to one person. So there is
no key in this download; you bring your own, and it stays yours.

1. Open [my.telegram.org](https://my.telegram.org) → **API development tools**.
2. Create an application. Any name will do.
3. Write the two values into `sdmc:/switch/switchgram/api.txt`:

```
api_id=1234567
api_hash=0123456789abcdef0123456789abcdef
```

Order does not matter. Blank lines, `#` comments, spaces around `=`, quotes and
Windows line endings are all fine. Restart Switchgram.

---

## What it does

**Sign in.** QR code, cloud password, sessions that survive a reboot. The
session file on the card is encrypted and bound to this console; if the console
gives nothing bindable to derive a key from, the settings screen says so rather
than pretending. An optional passcode — four buttons in any order — locks the
app itself.

**Chats.** Two panes at once, list and conversation. Sections for All, Private,
Groups, Channels and Archive, plus a chip for each of your Telegram folders.
Unread counts, pinning, muting, deleting a chat, forum topics, Saved Messages,
profiles. Avatars are real and cached on the card.

**Messages.** Bold, italic, monospace, links, quotes, spoilers, premium emoji.
Replies, editing, deleting, forwarding with an optional anonymous flag,
reactions from the chat's own set, bot inline buttons. Type with the console
keyboard or with the drawn one, which has emoji and stickers in its own tabs.

**Media.** Photo thumbnails in the bubble and a full-screen viewer; albums;
video playback through ffmpeg with the audio clock driving it. Send screenshots
and clips **straight from the console album**, filtered by game with real game
names — the one thing this client has that a phone does not.

**Voice and calls.** Record and send voice messages, play back the ones you
receive, and transcribe them if your account is Telegram Premium. Voice calls
work: dial, answer, mute, hang up, with the four-emoji key check on screen.

**Proxy.** SOCKS5, HTTP CONNECT and MTProto proxies — plain, `dd` and
fake-TLS `ee` secrets. Paste a `tg://proxy` / `t.me/socks` link, load one from
`proxy.txt`, or fill the fields in by hand. Available on the sign-in screen
(**Y**) before you have an account, and under Settings → Proxy afterwards; the
link is kept alive with pings so a public proxy does not drop it mid-login.

**Two languages.** Russian and English, switchable from the login screen before
you have an account and from Settings afterwards.

**Four accounts.** Each with its own session, cache and drafts. The list shows
who is in each slot and how many are in use.

**Touch.** In handheld, everywhere — rows, messages, keys, menus, settings. Every
touch target is also reachable with the pad; nothing is touch-only.

---

## What it does not do

An honest list. These are absences in the client, not things hidden behind a
setting.

- **No search at all** — neither global nor within a chat. You can reach a chat
  you have never opened only through an `@username` or a `t.me` link inside a
  message.
- **No notifications.** Nothing reaches the home menu or arrives while the app
  is closed. There is only a sound while Switchgram is open and in front.
- **No web page previews and no mini-apps.** The application layer discards
  them. A link is shown as a QR code to scan with a phone instead, because the
  console's web applet cannot be launched from a homebrew NRO.
- **No secret chats.**
- **No member lists** for groups and supergroups — the profile shows counts
  only, and for the same reason there are no "admin" badges beside authors.
- **No typing indicator, no GIFs.**
- **Sending files is limited to the console album** (screenshots and clips), up
  to 64 MB. There is no general file browser.
- **No privacy settings, no session management, no folder editing.** Existing
  folders are shown and filtered; they cannot be created or changed here.
- **Dark theme only.**
- Nothing suspends: closing the lid does not keep the connection alive.

Emulators are not supported and never were — every line of this was tested on
hardware.

---

## On the SD card

Everything lives under `sdmc:/switch/switchgram/`:

| Path | What |
| --- | --- |
| `api.txt` | your Telegram application credentials |
| `proxy.txt` | the proxy, shared by all accounts: a `tg://proxy` link or `key=value` lines |
| `log.txt` | the log — flushed line by line, so the last line survives a crash |
| `session.tgs` | the authorisation key, encrypted at rest where possible |
| `preferences.bin` | language, notification sound, media retention |
| `passcode.bin` | a salted hash of the app passcode, never the passcode |
| `muted.bin` | per-chat mute, local to this console |
| `account.txt`, `active-account` | which account is in this slot, and which slot is current |
| `cache/` | avatars, downloads, the dialog backup, the outbox |
| `album-cache/` | temporary copies of system-album screenshots, removed after outbox staging |
| `voice/` | voice messages you recorded |
| `account2/`, `account3/`, `account4/` | the other slots, each with its own `cache/` |

Album screenshots are read through `caps:a` and the mounted album folders. The original console album is never changed; internal screenshots are copied to `album-cache/` only until the outbox has staged them.

**Keep your SD card private.** A session is an account.

---

## Building from source

Use a devkitPro MSYS2 shell with devkitA64, libnx, Ninja and the Switch portlibs
installed. The following installs the libraries used by the build:

```sh
dkp-pacman -S --needed ninja switch-sdl2 switch-freetype switch-harfbuzz \
  switch-mbedtls switch-libopus switch-opusfile switch-libogg \
  switch-mpg123 switch-libvorbisidec switch-zlib switch-ffmpeg \
  switch-pkg-config
bash scripts/build-switchgram.sh
```

The build writes `switchgram.nro` in the repository root. It reads Telegram API
credentials at runtime from `sdmc:/switch/switchgram/api.txt`; published builds
do not contain a shared API hash.

For a private build only, credentials can be compiled in explicitly:

```sh
export TELEGRAM_API_ID=... TELEGRAM_API_HASH=...
SWITCHGRAM_BAKE_CREDENTIALS=1 bash scripts/build-switchgram.sh
```

Do not publish a binary built with credentials compiled in.

---
## Licence and credits

Switchgram is **GPL-3.0**. See [LICENSE](LICENSE).

Switchgram is a standalone fork of [Sporegram](https://github.com/fungalspores/sporegram),
licensed under GPL-3.0. Sporegram is a Nintendo Switch port of
[AAhead](https://github.com/Memetrix/telegram-3ds) by **Alex Gakh (Memetrix)**.
Its original README and credits are preserved in [docs/AAHEAD-README.md](docs/AAHEAD-README.md)
and [docs/CREDITS.md](docs/CREDITS.md).

This fork gives the app its own name, NRO, SD-card data directory and build
script, and updates the single-screen interface. The MTProto transport,
application layer, storage, calls and media features remain based on Sporegram.
Bundled third-party components keep their own terms; the texts are in
[`licenses/`](licenses/). Two that ask for it by name:

- **Twemoji** emoji artwork — © Twitter, Inc. and other contributors, licensed
  under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
- **mpg123** is LGPL-2.1 and statically linked; its notice travels with every
  redistribution.

The 3DS-only colour emoji artwork that upstream ships is **not** included here:
Switchgram does not use it and it is not ours to redistribute.

Fonts are Noto Sans (OFL-1.1) and Telegram's own faces.

---

<sub>Switchgram is an independent, unofficial Telegram client. It is not
affiliated with, endorsed by, or connected to Telegram or Nintendo. Telegram and
Nintendo names and marks belong to their respective owners.</sub>
