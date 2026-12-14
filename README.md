# Switch 2 Language Selector

Choose from **18 system language options** on a Japanese Nintendo Switch 2.
This version replaces the separate launcher for each language with an
interactive menu. Launching the app opens the menu without changing any settings.

## Install

Copy `switch2-language.nro` to `sdmc:/switch/` and open **Switch 2 Language**
from hbmenu. If you're upgrading, you no longer need the old per-language NROs.

## Change the system language

The menu highlights the current language when recognized. To switch to
Simplified Chinese, for example, select **Chinese (Simplified)** (`zh-Hans`)
and press **A**. To switch back, select **Japanese** (`ja`) and apply it.

| Action | Controller | Touchscreen |
| --- | --- | --- |
| Select a language | D-pad or either stick | Tap a language |
| Apply the selection | A | Tap **Apply** |
| Exit from either screen | + | Tap **Exit** |

After writing the setting, the app reads it back. If it matches, the screen
shows **Language saved and verified** and the new language. Selecting the
current language skips the write. Both messages stay on screen until you
exit. There is no countdown. If a change fails, the menu shows an error
so you can retry.

Reboot to check that the setting persists. Controller input was unreliable
on earlier kaiHEN setups. Both input methods still need hardware testing.

## Language menu

| Left column | Code | Right column | Code |
| --- | --- | --- | --- |
| Japanese | `ja` | French | `fr` |
| Chinese (Simplified) | `zh-Hans` | French (Canada) | `fr-CA` |
| Chinese (Traditional) | `zh-Hant` | German | `de` |
| Korean | `ko` | Italian | `it` |
| English (US) | `en-US` | Dutch | `nl` |
| English (UK) | `en-GB` | Polish | `pl` |
| Spanish (Spain) | `es` | Portuguese | `pt` |
| Spanish (Latin America) | `es-419` | Portuguese (Brazil) | `pt-BR` |
| Thai | `th` | Russian | `ru` |

## Build

Run `make` in the project root from a devkitPro shell with devkitA64 and
libounce installed. The Makefile uses libounce's `switch2_rules` and
`switch.specs` for the Switch 2 OUN0 platform marker.

## Credits

Idea and reference implementation: [hrvtuirvw/switch2-language-experiment](https://github.com/hrvtuirvw/switch2-language-experiment).
Its console runs, the MakeLanguageCode table, and the region/language readbacks are what this
project builds on. The language codes here were confirmed against that reference.

Entry chain: [pepsipu/ns2jb](https://github.com/pepsipu/ns2jb).
Switch 2 devkit: [ouncebrew/ounce-devkit](https://github.com/ouncebrew/ounce-devkit) and [ouncebrew/libounce](https://github.com/ouncebrew/libounce).
