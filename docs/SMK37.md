# How h1 sits on the SMK-37 Elite

The [README](../README.md) is the guide to playing and installing. This page is for working on the port: how the
Elite runs firmware written for the FM-1, the names h1's own docs use, and how h1's updates come in.

## The hardware

The SMK-37 Pro, Elite and MKE-P37 are built around the FM-1's chip (JieLi AC791N) and the same 1.54" 240 x 240
panel. felucca-bsp's `boards/smk37/` layer and fm1-base's `smk37-inhouse` branch run fm1-base apps on them with the
FM-1's controls laid out on the SMK's buttons and encoders (`base/include/plat.h`, `PLAT_SMK37`), plus its own:
the pads, faders, bank buttons, wheels and pedal (`h1_pad`, `h1_fader`, `h1_knob_bank`, `h1_fader_bank` in
`core/h1.h`). `app/fm1.toml` picks the board and model (`board = "smk37"`, `model = "elite"`).

h1's core is shared with h1 and still builds for the FM-1, as h1 does: the few places it differs on the SMK-37 are
under `PLAT_SMK37` (the opening, `H1_INTRO`; the screen's button names, `H1_EDIT_NAME`, `H1_GLO_NAME`,
`H1_REC_NAME`), left as they are so h1's updates merge cleanly. This repo builds, tests and releases the Elite only.

## The FM-1's names

h1's code, its guide at [jakehandy.com/h1](https://jakehandy.com/h1) and its own docs name the FM-1's controls.
On the Elite they are:

| FM-1 | SMK-37 Elite |
|---|---|
| KNOB 1-4 | encoders K1-K4 |
| MASTER | encoder K5 (a virtual knob: its level is kept through a power-off) |
| SELECT | encoder K6 |
| ALGORITHM | encoder K7 |
| PRESETS | encoder K8 |
| FX | FX |
| SEL | SCALE |
| ENV | CHORD |
| LFO | NOTE REPEAT |
| EDIT | PARA |
| GLO | GLOBE |
| HOME | PATCH |
| SAVE | BT |
| ARP | ARP |
| SEQ | SEQ |
| PLAY | SEQ PLAY |
| REC | SEQ REC |
| OCT - / + | OCTAVE - / + |
| the 27 keys (F3-G5) | all 37 keys, C3-C6: F3 plays what the FM-1's lowest key plays, the five below and the five above go on from it |
| the 16 white keys as steps | the 16 pads (the SMK has no key LEDs) |

The pictures answer to the notes played, so the ten outer keys draw too (TWANG's eight strings, BARD's staff); KOI's
pond spans the SMK's keyboard, C3 to C6, where on the FM-1 it spans F3 to G5. BLAB's WRITE types on F3-G5 only (the
FM-1's 27 keys); the outer keys play.

## The opening

At power-on, on the black (h1 has no splash, so no cream screen first): "handy-1" folds into "h1", as the title does
on [jakehandy.com/h1](https://jakehandy.com/h1). "andy-" slides behind the h and the 1 follows it in, the word
growing as it shortens (the site's 1.1 s fold and its `cubic-bezier(.65, 0, .25, 1)`), its colour drifting through
the site's colours. Then the instrument's name comes up as usual. It takes about 2.6 s; any key, pad, button or
encoder ends it at once, and the sound works from the start. It is lettered in h1's own stroke font, drawn from
strokes (`core/ui.c`, `draw_intro`): no image in flash, about 1.6 KB of code. The screen shows one colour at a time
(an intensity framebuffer and a palette), so the site's rainbow across the letters is a colour that moves through
them over time instead.

## Building

```
./build.sh                  # app/build/h1-smk37-elite.fwsc
sh tests/run_tests.sh       # the tests, on the simulated SMK-37 Elite
sh tests/run_fuzz.sh        # the crash hunt
```

The firmware needs JieLi's toolchain and the AC79 SDK (`JIELI_TOOLCHAIN`, `AC79_SDK`: see `base/README.md` and
`.github/workflows/ci.yml` for where CI gets them). On Linux kernels with high-entropy ASLR (WSL2 on 6.x among them)
the tests' AddressSanitizer runs loop on `DEADLYSIGNAL`: run them under `setarch "$(uname -m)" -R`.

The top-level `firmware.json` (for firmware hubs) is the Elite's, a copy of `app/build/firmware-smk37-elite.json`.

## h1's updates

This repo is h1's history with the port on top, so h1's commits merge in as they are, and every update arrives as
a pull request to review:

- **By itself, daily:** `.github/workflows/h1-updates.yml` (also Actions, "h1 updates", Run workflow) merges
  [h1's main](https://github.com/jakehandy/h1) into this repo's `main` on a branch `h1-sync/<h1's commit>`, runs the
  tests on the SMK-37 Elite, opens a pull request and starts CI on it (the firmware build). Merge it when it is
  green. When h1 has nothing new, it does nothing.
- **What it settles by itself:** h1 is the FM-1's, so this repo removed what is only the FM-1's (the browser
  simulator's rfm1 port, its tools and `dist/h1.rfm1`) and wrote its own `README.md`,
  `docs/RELEASE-CHECKLIST.md` and Firmware Hub card (`fmhub.json`, `tools/hub_card.py`, `docs/img/hub-card.webp`)
  in place of h1's. When h1 changes a removed file, it stays removed; when h1 changes any
  of those, this repo's are kept (`KEEP_OURS` in `tools/sync_h1.sh`). Read h1's change in the
  pull request for news worth bringing into the README by hand, such as a new instrument.
- **When it needs a hand:** any other conflict with the port's own changes, or an update to h1's own workflow files
  (which the workflow's token may not push), opens an issue instead. On a clone:

  ```
  git checkout main && git pull && git submodule update --init --recursive
  sh tools/sync_h1.sh --push       # merges what it can, lists what is left; resolve, git add, git commit,
                                   # then run it again: it tests, pushes the branch and opens the pull request
  ```
- **fm1-base:** h1 pins fm1-base's `main`; this repo pins `smk37-inhouse` (main with the SMK-37 board). When h1 moves
  its pin, the script takes the newest `smk37-inhouse` if that already has h1's commit, and otherwise leaves the
  base for a look (smk37-inhouse merges fm1-base's main regularly, so waiting a little usually settles it).
- **BLAB:** merged here from h1's pull request [#53](https://github.com/jakehandy/h1/pull/53) before h1 merged it.
  If h1 merges it as those commits, the sync brings it in as nothing new; if it is rewritten first, the sync stops on
  BLAB's files for a hand merge (take h1's, then put back this repo's per-voice starting phrases, `WORDS0`).
