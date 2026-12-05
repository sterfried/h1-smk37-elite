# Release checklist (SMK-37 Elite)

What has to be true before a `vX.Y.Z` tag is pushed. Tick a box only after doing it on an SMK-37 Elite.

Done so far (2026-11-30, one unit): the development build installed by `fm1_install.py`, with sound, the screen,
every button and encoder and all 37 keys working. BLAB and GABBA played on the unit on 2026-12-01.

## 0. Before touching the unit

- [ ] CI is green on the commit to be released: the host tests, the crash hunt, and the firmware job's build with
      JieLi's toolchain. Read the firmware job's log for the sizes: the app has to fit its flash slot, and the pool
      and `.data`/`.bss` have to fit RAM, with fm1-base's 8 KB spare (the build refuses when they don't).
- [ ] Get the package to test: CI's `h1-release-test` artifact (the next release built as it will be, with `-test`
      on its name), or Actions, **Build and attest firmware**, **Run workflow** on that commit, for a development
      build with identity `SMK-37 Elite_400`.
- [ ] Back up the unit with whatever it runs now: the stock firmware's presets live in flash h1 also uses.

## 1. Install

- [x] Install with `python3 base/tools/fm1_install.py <package>.fwsc`. It finishes without an error, and the Elite
      restarts into h1.
- [ ] `python3 base/tools/fm1_install.py --info` answers the package's identity.
- [ ] Install the new package over the last release (an update). Settings and the loop are kept.

## 2. It works

- [x] All 37 keys sound.
- [x] Every encoder and button does what the README's Controls table says.
- [ ] PRESETS goes through all eighteen instruments. Each one draws, animates smoothly and sounds; the eight
      algorithms of each change the sound and the picture.
- [ ] No crackle or dropouts with eight notes held on the heavy instruments (TWANG, BARD, KOI, BLAB).
- [ ] K5 goes from silent to full without clicks. Headphones and the speaker both play.
- [ ] Loop: SEQ REC, play a take, SEQ REC again, it loops, overdub, hold SEQ REC clears.
- [ ] Step: hold SEQ, the pads show the steps; a pad moves the cursor, the keys write, PARA leaves a rest.
- [ ] LAYERS: record a loop, change instrument, play over it: two layers. Hold SEQ PLAY: the pads are the layers.
- [ ] Faders 1-3 move the layers' volumes and fader 4 the instrument's; FADER BANK and KNOB BANK step and light.
- [ ] The pitch wheel bends, the mod wheel adds vibrato, a sustain pedal sustains.
- [ ] Pads in LOOP mode play at their velocity.
- [ ] MIDI in over USB plays notes, and CC 20 to 23 move the four knobs. MIDI out carries the keys and pads.
- [ ] USB audio records ten channels.
- [ ] Change the instrument, an algorithm and a knob, wait ten seconds, switch off and on: they come back. A loop
      closed a few seconds before switching off comes back.
- [ ] Leave it running for thirty minutes. No freeze, no SAFE MODE.

## 3. Recovery

- [ ] Hold SEQ REC while switching on: the Elite enters the chip's update mode, and the installer can write h1 again.

## 4. Release

- [ ] `CHANGELOG.md`'s top section is the version, with what changed.
- [ ] Tag `vX.Y.Z` on the tested commit and push the tag. `.github/workflows/release.yml` checks the tag against
      the changelog, builds `h1-smk37-elite-X.Y.Z.fwsc`, runs the tests, attests the package and publishes the
      release.
- [ ] Download the published package and check it against `SHA256SUMS`.
- [ ] Put that package in `docs/try/` (the old one out) and point the README's two emulator links at it: fm1-emu's
      `?package=` loads only from a site with CORS (raw.githubusercontent.com), not from a release download.
