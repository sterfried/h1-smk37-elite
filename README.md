# h1 for the M-VAVE SMK-37 Elite

Custom firmware for the M-VAVE SMK-37 Elite: eighteen instruments with dynamic visuals, each with eight algorithms
and four live knobs, plus a loop recorder with layers, a step sequencer on the pads, an arpeggiator and a
metronome. All 37 keys, the pads, the faders, the wheels and a sustain pedal play it.

It is an unofficial port of [h1](https://github.com/jakehandy/h1) by Jake Handy, which is firmware for the M-VAVE
FM-1, built on [fm1-base](https://github.com/charlesvestal/fm1-base). This repo is for the **SMK-37 Elite only**.
The Pro and the MKE-P37 are the same hardware under other identities, but nothing here is built, tested or
released for them. For the FM-1, use h1 itself. h1's updates come into this repo by pull request
([h1's updates](#h1s-updates)).

**Try it in your browser:** [h1 0.4.1 on the emulated SMK-37](https://joakimeriksson.github.io/fm1-emu/smk37/?package=https://raw.githubusercontent.com/sterfried/h1-smk37-elite/main/docs/try/h1-smk37-elite-0.4.1.fwsc&name=h1%20for%20SMK-37%20Elite%200.4.1) (Joakim Eriksson's
[fm1-emu](https://github.com/joakimeriksson/fm1-emu): the release's own package, unchanged, on an emulated SMK-37) ·
**Download:** [Releases](https://github.com/sterfried/h1-smk37-elite/releases/latest) · **Install:** [below](#install)

> **Early.** It has run on one SMK-37 Elite so far: sound, screen, every button and encoder, and all 37 keys work.
> The pads as steps, the faders, the bank buttons, the wheels and the pedal pass the tests on the simulated
> SMK-37, but are new on a unit. Back up first, and read [Known gaps](#known-gaps) before you install.

<p>
<img src="docs/img/opening.gif" width="104" alt="The opening: handy-1 folds into h1"> <img src="docs/img/cozy.webp" width="104" alt="COZY"> <img src="docs/img/orbit.webp" width="104" alt="ORBIT"> <img src="docs/img/koi.webp" width="104" alt="KOI"> <img src="docs/img/haunt.webp" width="104" alt="HAUNT"> <img src="docs/img/tide.webp" width="104" alt="TIDE"> <img src="docs/img/pip.webp" width="104" alt="PIP">
<img src="docs/img/bonk.webp" width="104" alt="BONK"> <img src="docs/img/urchin.webp" width="104" alt="URCHIN"> <img src="docs/img/twang.webp" width="104" alt="TWANG"> <img src="docs/img/lava.webp" width="104" alt="LAVA"> <img src="docs/img/knot.webp" width="104" alt="KNOT"> <img src="docs/img/ink.webp" width="104" alt="INK">
<img src="docs/img/bard.webp" width="104" alt="BARD"> <img src="docs/img/turbo.webp" width="104" alt="TURBO"> <img src="docs/img/tilt.webp" width="104" alt="TILT"> <img src="docs/img/plunk.webp" width="104" alt="PLUNK"> <img src="docs/img/blab.webp" width="104" alt="BLAB"> <img src="docs/img/gabba.webp" width="104" alt="GABBA">
</p>

## The instruments

Turn PRESETS (K8) to change instrument and ALGORITHM (K7) to change algorithm. K1–K4 are the four live knobs.

| | Sound | Knobs |
|---|---|---|
| **COZY** | lo-fi keys | DUST, WOW, MUFFLE, SWAY |
| **ORBIT** | space synths | SWEEP, SPIN, SHIMMER, GRAVITY |
| **KOI** | struck metal and wood: handpan, kalimba, marimba | MALLET, RIPPLE, LINGER, SINK |
| **HAUNT** | spooky ambient | FOG, DREAD, SHIVER, DEPTH |
| **TIDE** | analog pad | GLOW, HALO, DRIFT, SURGE |
| **PIP** | chiptune | SHAPE, WOBBLE, ZAP, CRUNCH |
| **BONK** | drum kit, a drum on every note of the octave | TUNE, DECAY, PUNCH, DIRT |
| **URCHIN** | FM | RATIO, DEPTH, FUZZ, TAIL |
| **TWANG** | plucked strings, from recordings of real ones: harp, guitars, sitar, banjo, koto, bass, and a bowed cello | DAMP, PICK, TONE, BUZZ |
| **LAVA** | wavefolder bass | FOLD, HEAT, LEAN, SUB |
| **KNOT** | additive bells | BLOOM, RING, TWIST, WARP |
| **INK** | gliding lead | SLIDE, SHAKE, PRESS, DRY |
| **BARD** | medieval, from recordings of real instruments: lute, harp, psaltery, gurdy, rebec, shawm, bagpipe, organ, over a drone | DRONE, COURSE, BITE, AGE |
| **TURBO** | eighties synths, a little tape-warped | CHORUS, TAPE, GLARE, DRIVE |
| **TILT** | electronic drum kits on a pinball table: the kick is the flippers, the snare and toms are the bumpers, the crash fires the plunger | TUNE, DECAY, BOUNCE, BITS |
| **PLUNK** | drum kits of recorded hits: gong, bells, darbuka, congas, timpani, anvil | TUNE, DECAY, WIND, STORM |
| **BLAB** | a voice that sings words, one syllable a key | WORDS, MOUTH, DRAWL, AIR |
| **GABBA** | hardcore: distorted kicks played as notes, and the rave's leads | PUNCH, DRIVE, TAIL, TONE |

h1's guide at [jakehandy.com/h1](https://jakehandy.com/h1) covers every instrument's knobs and algorithms, the
settings pages and recording in depth. It is written for the FM-1, so its buttons have other names: the
[button names](docs/SMK37.md#the-fm-1s-names) translate them. BLAB and GABBA are not in it yet (below).

### BLAB

BLAB sings: every key sings the next syllable of a phrase at its pitch, and a chord sings it through all its notes,
as a vocoder does. Each algorithm is a voice with its own head on the screen: ROBOT (a 16-band vocoder), CHOIR,
TALK, WHISP, CHIP, MONK, DIVA and ALIEN. K1 WORDS picks one of twenty-six phrases, or all the way down your own
words; K2 MOUTH runs from a giant's mouth to a chipmunk's, K3 DRAWL from snappy to lazy consonants, K4 AIR adds
breath. Each voice starts on a sound that suits it: ROBOT BEEP BOOP, CHOIR AAH OOH, TALK WAH WAH WOW, WHISP HUSH
HUSH, CHIP PEW PEW ZAP, MONK OHM, DIVA OOH LA LA, ALIEN WE COME IN PEACE.

**Your own words:** press PARA on BLAB to WRITE. Keys F3 to G5 are the letters A to Z and a space, each sung as you
type it; OCTAVE − takes one back, OCTAVE + is a space, both together clear. Press PARA again, or PATCH, and the
keys sing your words. The keys outside F3–G5 don't type: they play. BLAB is Jake Handy's, from h1's pull request
[#53](https://github.com/jakehandy/h1/pull/53), merged here before h1 has.

### GABBA

GABBA is hardcore, and this repo's own. Half of it is the kick played as notes: a sine that falls from high up onto
the key's pitch, two octaves down, driven until it is nearly square, so every key is a tuned kick and a run of them
is a bassline. The other half is the rave's leads, driven the same way.

| Algorithm | What it is | Its stage |
|---|---|---|
| THUNDER | the kick | the main stage |
| HOOVER | two swept saws and a swoop up into the note | a big top |
| SCREECH | a saw through a squealing filter that falls | lasers from the booth |
| STAB | a short chord: the note, a fifth and an octave | three screens |
| DOOM | a slow kick, further down and darker | a gothic arch in fog |
| SPEED | a short kick that is all punch | strobes over a pit that never stops |
| ALARM | a siren | beacons on the truss |
| TERROR | the kick torn up with noise and crushed | a bent truss on fire |

The picture is a festival at night: a small DJ on a stage and the crowd in front. At rest the DJ nods, the crowd
sways and the stars twinkle. A note fires the light at its pitch and the people under it jump with their arms up; a
kick puts the DJ's fist up and flashes the screen, which shows the wave that is playing.

- **K1 PUNCH:** how far the kick falls (on the leads: their swoop, the stab's bite, the siren's speed). The crowd jumps higher.
- **K2 DRIVE:** how hard it is clipped. Flames go up at the front of the stage.
- **K3 TAIL:** how long the kick rings (on the leads: the hoover's sweep, the screech's fall, the stab's length). The lights stay on longer.
- **K4 TONE:** dark to harsh. The stage's lighting: dark and moody at the bottom, washed in light at the top, with wide beams.

## Install

> Every firmware keeps its work in the flash in its own way. **Back up first:** the stock firmware's presets live in
> flash that h1 also uses, and at its first start h1 clears its own settings area, so whatever another firmware saved
> there is gone. h1 is community firmware with no warranty, and has nothing to do with M-VAVE.

Download `h1-smk37-elite-X.Y.Z.fwsc` from [Releases](https://github.com/sterfried/h1-smk37-elite/releases) (or
build it: [For developers](#for-developers)). To try it first, [play it in the emulator](https://joakimeriksson.github.io/fm1-emu/smk37/?package=https://raw.githubusercontent.com/sterfried/h1-smk37-elite/main/docs/try/h1-smk37-elite-0.4.1.fwsc&name=h1%20for%20SMK-37%20Elite%200.4.1): `docs/try/` keeps
a copy of the release's package for it (byte for byte the release's, see its `SHA256SUMS`), because the emulator
can only load a package from a site that allows it (raw.githubusercontent.com does, release downloads don't). Then, from a clone of this repo (`git clone --recurse-submodules`),
with the Elite connected over a USB cable that carries data:

```
pip3 install mido python-rtmidi
python3 base/tools/fm1_install.py h1-smk37-elite-X.Y.Z.fwsc
```

It asks before it writes and checks what the Elite answers afterwards. The installer refuses an FM-1 package on
the SMK-37 and the other way round, so use the `-smk37-elite` file. This port is not on The Firmware Hub.

**Leaving h1:** h1's package carries an update loader, so another firmware's installer can write over it. Going
back to the stock firmware has not been tried yet.

**If something goes wrong:**

- **An install stopped halfway:** plug the Elite back in and run the installer again. The loader picks up where it stopped.
- **h1 doesn't start:** after two failed starts it comes up in SAFE MODE. There is no sound, but USB works, so the installer can write h1 again or another firmware.
- **Nothing reaches it:** hold **SEQ REC** while you switch it on. That is the chip's own update mode, in ROM, and it can't be overwritten.

## Controls

| Control | What it does |
|---|---|
| PRESETS (K8) | Instrument |
| ALGORITHM (K7) | One of the instrument's eight algorithms. Each keeps its own four knob settings |
| K1–K4 | Home screen: the instrument's four live knobs. Settings page: its four columns |
| K6 | Home screen: tempo. Settings page: next page. Writing steps: moves the cursor |
| K5 | Volume of everything. A ring in the middle of the screen shows it while it turns, marked GLOBAL |
| FX, SCALE, CHORD, NOTE REPEAT, GLOBE, ARP, SEQ | Open that settings page (FX, KEYS, ENV, LFO, GLOBAL, ARP, SEQ). Press it again, or PATCH, to go back. K6 goes on past SEQ to the MIDI, SETUP and PLAY pages |
| < and > | The previous and next settings page |
| SEQ REC / SEQ PLAY | Loop: SEQ REC arms a take, again closes it, again overdubs. SEQ PLAY stops and starts it, and the loop is kept through a power-off. Step: SEQ REC turns step-write on and off, SEQ PLAY runs the pattern |
| PARA | Pins the knob strip on the home screen. On a settings page: back home with the strip up. Writing steps: leaves a rest. On BLAB: WRITE |
| OCTAVE − / + | Octave, two each way. Press both for the middle octave |
| hold PARA, turn K5 or K6 | Volume of the instrument in hand. The same ring, marked INSTRUMENT. K5 sets it to where the knob stands, K6 moves it a step a click. Holding PARA alone shows where it stands |
| hold SEQ | Swap LOOP and STEP |
| hold GLOBE | Metronome: CLICK REC, CLICK ON, CLICK OFF |
| SEQ + SEQ REC | LAYERS on and off (on by default): with it on, each take keeps its own instrument, algorithm and settings |
| hold SEQ REC | Clear the loop or the pattern. With LAYERS on: clear what was recorded on the instrument in hand. Keep holding to three seconds and the screen asks `TAP SEQ REC: CLEAR ALL`: tap SEQ REC within three seconds to clear everything, or any other button to keep it |
| hold SEQ PLAY | With LAYERS on: the layer view. The pads (and the white keys) are the layers: tap one to mute it, hold one to solo it, hold one and turn K6 for its volume, hold one and press SEQ REC to clear it. A quick tap of SEQ PLAY still stops and starts |
| hold SEQ PLAY, press OCTAVE + / OCTAVE − / PARA | SONG: OCTAVE + makes a part of the layers heard now (up to 16), OCTAVE − takes the last part off, PARA turns the song on and off. On, the loop plays one part a pass, in order, round and round |
| hold PATCH | Silence everything |
| hold OCTAVE − and OCTAVE + | USB host for a keyboard, or back to the computer (a tap of both is the middle octave) |
| hold BT | Reset the algorithm in hand: its four knobs go back to how they came (everything else saves by itself) |
| hold BT for two seconds | Reset this instrument: every algorithm's knobs, and its FX, ENV, LFO and ARP pages |
| hold BT for four seconds | Reset every instrument, and the KEYS and GLOBAL pages. The sequencer and what it holds are left alone |

A button with a hold does its tap when you let go, so holding SEQ or GLOBE never opens the page, and holding PARA
never pins the strip.

K5 is one knob for two volumes. After you have turned it with PARA held, the volume of everything stays put until
you turn K5, without PARA, back through where it was. Until then the ring shows the volume that is held, and a small
dot outside the ring shows where the knob is.

### The keys, pads, faders and wheels

| Control | What it does |
|---|---|
| The 37 keys, C3–C6 | Play the instrument in hand. F3 is h1's lowest key; the five below and the five above go on from it, and the pictures answer to all of them |
| Pads in STEP mode | The step pattern, in reading order (1–8 the top row, 9–16 the bottom): lit in the instrument's colour where the pattern has notes (one step a pad up to 16 steps, two up to 32, four up to 64). A pad moves the step cursor to its step and turns step writing on, and you hear what is there: then the keys write it and PARA leaves a rest. Pads past a shorter pattern stay dark |
| Pads in the layer view | Hold SEQ PLAY: the pads are the layers (tap to mute, hold to solo, hold one and turn K6 for its volume), lit while heard |
| Pads in LOOP mode | 16 notes from C3 (moved by OCTAVE and TRANSP), chromatic and not snapped to the scale, at the velocity you hit them: the bottom row C to G left to right, the top row G# to D#. On BONK, TILT and PLUNK that is a drum on every pad. They record into the loop like the keys |
| KNOB BANK | K1–K4 on the home screen: the instrument's four live knobs, or the FX page's four (ECHO, TIME, SPACE, TONE). Its LED is lit on FX. On a settings page K1–K4 turn that page's columns either way |
| Faders 1–3 | The volume of three loop layers, numbered as in the layer view: 1–3 at first |
| Fader 4 | The volume of the instrument in hand, as holding PARA and turning K5 |
| FADER BANK | Faders 1–3 to the next three layers: 4–6, 7–9, 10–12, 13–15, 16, then 1–3 again. Its LED is lit off 1–3 |
| Pitch wheel | Bends the sound over the MIDI page's BEND range: 2 semitones, or 12 when BEND is 12 |
| Mod wheel | Vibrato, as CC 1 over MIDI does |
| Sustain pedal | Sustains. Either kind of pedal works: plug it in before switching on, as the rest position is read then |

A fader does nothing until it moves, so faders left anywhere change nothing at power-on or when the bank changes.
KNOB BANK and the fader bank are not saved: every start is on the live knobs and layers 1–3. The wheels and the
pedal go out over USB MIDI (pitch bend, CC 1, CC 64), as the knobs' CC 20–23 do.

**The PLAY page** (K6 on past SETUP) is for playing out:

| Knob | Setting | What it does |
|---|---|---|
| 1 | FX | EACH, or ALL: every instrument gets the FX of the one in hand, so changing instrument (or a layer on another) no longer changes the echo or the space |
| 2 | MAX VOL | A cap on K5, 100% down to 20%, so the Elite can be handed to someone without it getting loud |
| 3 | KEY VEL | The velocity the keys play at: 127, or down to 32, to sit with an external keyboard's softer notes |
| 4 | TRANSP | The keys and pads up or down to 12 semitones. Scale and root stay on the keys you play |

### Layers and songs

**LAYERS** gives the sequencer more than one instrument, and it's on unless you turn it off with SEQ + SEQ REC.
Record a loop, change the instrument (or just its knobs), press SEQ REC and play over it: that take is a new layer.
Each layer keeps its own instrument, algorithm, four knobs, ENV and LFO, as they stood when its take ended. Up to
sixteen layers; a loop is 1 to 128 bars (BARS on the SEQ page) and holds 1,024 notes across all its layers. With a
loop recorded, BARS is the next take's length: longer, and the loop repeats itself out to it first; shorter, and the
take repeats over the whole loop. Steps work the same way: each run of step-write is a layer.

The loop is saved as soon as a take is closed and comes back after a restart. The step pattern and every
instrument's settings save by themselves.

**SONG** plays parts of the layers one after another. In the layer view (SEQ PLAY held), mute the layers a part
should leave out and press OCTAVE +: that is a part. Make up to sixteen, then press PARA to turn the song on. The
loop plays one part a pass and goes back to the first after the last.

## USB audio and MIDI

Plug the Elite into a computer or a phone with a USB cable that carries data. It shows up as one device with two
parts.

**Audio.** An audio input, like a USB microphone, with ten channels at 44.1 kHz. Pick it as the input in a DAW, a
recording app or the system's sound settings, and record. Nothing plays back through it.

| Channels | What's on them |
|---|---|
| 1–2 | The whole mix at K5's volume, the same as the speaker |
| 3–4 | Stem 1: the instrument of the first layer in the layer view |
| 5–6 | Stem 2: the instrument of the next layer on another instrument |
| 7–8 | Stem 3: the next one again |
| 9–10 | Stem 4: everything else |

Each stem is dry: ECHO, SPACE, TONE, the metronome and the cue voice are only on 1–2. A recording app that wants
stereo takes channels 1 and 2. To split a ten-channel file into five stereo ones, run
`python3 tools/h1_stems.py REC.wav --split OUTDIR`.

**MIDI in,** on any channel (or the one CHAN on the MIDI page picks): notes play the instrument in hand at their
velocity, CC 20 to 23 turn the four knobs, CC 123 stops every note. Pitch bend (BEND), the mod wheel (WHEEL) and a
sustain pedal (PEDAL, CC 64) are off until you turn them on, on the MIDI page. The loop and the step sequencer record
the velocity.

**MIDI out,** on channel 1 (or CHAN's): the notes of the keys, the pads, the arpeggiator and the sequencer, the
knobs as CC 20 to 23, and the wheels and pedal. A note that came in over MIDI isn't sent back out.

**The loop as a MIDI file.** Send the SysEx message `F0 7D 68 31 4C F7` and h1 sends the loop back as SysEx. Save it
to a `.syx` file and run `python3 tools/h1_loop_mid.py loop.syx loop.mid`: one track a layer, at the loop's tempo.

**A USB keyboard, with no computer.** Hold **OCTAVE −** and **OCTAVE +** together for a second and the USB port
turns host: plug in a USB-MIDI keyboard or controller and play h1 from it. While it's a host there's no USB audio
and no MIDI to a computer. Hold both again to go back; the Elite always starts as a USB device.

## Known gaps

- **No key LEDs.** The SMK has none, so the step pattern and the scale are not shown on the keys (the pads show the steps).
- **The keys play at a fixed velocity** (PLAY's KEY VEL), though the SMK's keys sense it. The pads use theirs.
- **Not used yet:** pad pressure.
- **The panel** gets fm1-base's bare setup, not M-VAVE's register values. SETUP's SCREEN still changes its clock.
- **Storage:** the settings are at the SMK's settings pair (0xEB000), inside the stock firmware's resources. At its
  first start h1 clears its own windows, so whatever another firmware saved there is gone: back it up first.

## h1's updates

This repo is h1's history with the port on top, so h1's commits merge in as they are, and every update arrives as a
pull request to review. Once a day `.github/workflows/h1-updates.yml` merges h1's main into this repo's on a branch
`h1-sync/<h1's commit>`, runs the tests, and opens a pull request (or an issue, when a conflict needs a hand).
`tools/sync_h1.sh` does the same on a clone. h1 is written for the FM-1, so the sync keeps this repo's own files: a
file removed here as the FM-1's stays removed, and this README stays the Elite's. Details in
[docs/SMK37.md](docs/SMK37.md#h1s-updates).

## For developers

```
core/    the whole firmware: portable C99, no libc, no malloc
app/     the device: fm1-base's app, a thin pass-through to core/
base/    fm1-base (a git submodule, with felucca-bsp inside it), on its smk37-inhouse branch
port/    the core alone on a computer (pictures, WAVs)
tests/   the device app in fm1-base's simulated SMK-37 Elite, the core's own tests, and the crash hunt
```

- `./build.sh` builds `app/build/h1-smk37-elite.fwsc`, a development build with identity `SMK-37 Elite_400`
  (`app/fm1.toml`: board `smk37`, model `elite`). It needs JieLi's toolchain and the AC79 SDK (`base/README.md`).
  `./build.sh --release X.Y.Z` builds `h1-smk37-elite-X.Y.Z.fwsc`, identity `SMK-37 Elite_4XXYYZZ`.
- `sh tests/run_tests.sh` builds the device app for the host and runs it on the simulated SMK-37 Elite, then the
  core's own tests. It needs only a C compiler and Pillow. On Linux kernels with high-entropy ASLR (WSL2 among them)
  run it under `setarch "$(uname -m)" -R`.
- `sh tests/run_fuzz.sh` is the crash hunt: the core under the compiler's address and undefined-behaviour checkers,
  fed any saved state and any panel input.
- The chip's second core renders half the voices. `FM1B_CPU2=0 ./build.sh` builds the firmware without it.
- CI (`.github/workflows/ci.yml`) runs the tests and the crash hunt and builds the firmware on every push and pull
  request. A tag `vX.Y.Z` runs `.github/workflows/release.yml`, which builds, tests, attests and publishes the
  release: go through [docs/RELEASE-CHECKLIST.md](docs/RELEASE-CHECKLIST.md) first.

[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) (h1's) describes how the code is laid out, and
[docs/SMK37.md](docs/SMK37.md) how the port sits on it.

## Licence

h1 and this port are [MIT](LICENSE). The recordings BARD, TWANG and PLUNK are built on are public domain (CC0);
[docs/SAMPLES.md](docs/SAMPLES.md) credits each one.

The firmware package also contains [fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal and
[felucca-bsp](https://github.com/hugelton/felucca-bsp), which come from [Felucca](https://github.com/hugelton/Felucca)
by Leo Kuroshita, Hügelton Instruments. Both are MPL-2.0, unchanged, and their source is the `base` submodule at the
commit a release was built from. Their notices are in `base/LICENSING.md` and `base/bsp/NOTICE`.

M-VAVE, FM-1 and SMK-37 are trademarks of their owners. This port is not affiliated with M-VAVE or with Jake Handy.
