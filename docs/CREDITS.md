# Credits & notices

**Switchgram** is a standalone GPL-3.0 fork based on
[Sporegram](https://github.com/fungalspores/sporegram), by fungalsores. Sporegram
is a Nintendo Switch port of AAhead. Its MTProto transport, application layer,
storage, calls and text engine are credited to AAhead and its author below.
The Switch interface, SDL2/FreeType drawing layer, media path, `audin`/`audout`
capture and playback, and application-layer additions originated in Sporegram.
This fork adds Switchgram branding, its separate data namespace and build
packaging, and the current minimal interface changes.

Sporegram upstream: <https://github.com/fungalspores/sporegram>.
AAhead upstream: <https://github.com/Memetrix/telegram-3ds>, ported from commit
`18dfa48`. Its own readme is kept at [AAHEAD-README.md](AAHEAD-README.md).

AAhead is created by Alex Gakh / Memetrix, with substantial AI assistance in
implementation, testing, documentation and visual tooling. LLM-generated
content: **yes**. Sporegram's upstream credits identify LLM-generated content as
well; see its repository for the full history.

Built on the work of devkitPro, Universal-Team, and the authors of the libraries
listed in [the third-party licence index](../licenses/README.md). Thank you to
the 3DS homebrew community and the Telegram API ecosystem.

The application source is distributed under GPLv3. Third-party source and
artwork keep their respective licences; the GPL does not grant rights to
third-party trademarks or proprietary artwork.
- **Twemoji:** Twitter, Inc. and other contributors, CC BY 4.0. Images are resized
  and packed for the 3DS. [Licence](../licenses/Twemoji-CC-BY-4.0.txt).
- **Noto fonts:** Google and contributors; OFL/Apache terms as recorded in
  [the licence index](../licenses/README.md).
- **SDL2** (Zlib), **FreeType** (taken under the FreeType Licence),
  **HarfBuzz** (MIT) and **FFmpeg** (LGPL-2.1-or-later, statically linked) are
  linked by the Switch build only. FreeType asks to be credited in the
  documentation of anything that uses it, and this is that credit: portions of
  this software are copyright © The FreeType Project (<https://freetype.org>),
  all rights reserved.
- **AAhead banner:** a paper-plane model supplied by the project author, with
  procedural pedestal, lettering and CGFX export. [Editable source](../art/banner3d/).

Telegram and Nintendo names belong to their respective owners. This
project is independent and is not endorsed by those companies.
