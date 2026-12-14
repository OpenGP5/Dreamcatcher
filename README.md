<h1 align="center">Dreamcatcher</h1>

<p align="center"><b>Ambient firmware for the Valeton GP-5: micro-looper, delay, granular effects and reverb.</b></p>

<p align="center">
  <a href="https://github.com/OpenGP5/Dreamcatcher/releases/latest"><img alt="Version 1.6.0" src="https://img.shields.io/badge/version-1.6.0-3cc0c1?style=flat-square"></a>
  <a href="https://github.com/OpenGP5/OpenGP5"><img alt="Built on OpenGP5 1.1.0" src="https://img.shields.io/badge/built%20on-OpenGP5%201.1.0-5b6b7b?style=flat-square"></a>
  <a href="LICENSE"><img alt="Licence: MIT" src="https://img.shields.io/badge/licence-MIT-3ee8b5?style=flat-square"></a>
</p>

<p align="center">
  <a href="https://opengp5.github.io/docs/firmwares/dreamcatcher/"><b>User guide</b></a> ·
  <a href="https://github.com/OpenGP5/Dreamcatcher/releases/latest"><b>Download</b></a> ·
  <a href="https://opengp5.github.io/flasher/"><b>Flash from your browser</b></a> ·
  <a href="https://github.com/OpenGP5/Dreamcatcher/issues">Report a problem</a>
</p>

<p align="center"><img src="docs/pedal.jpg" alt="A Valeton GP-5 running Dreamcatcher, with the CLOCK setting on the screen" width="420"></p>

---

- **Looper:** records the input continuously. Pressing the foot switch keeps the last moments as a loop. TAPE mode changes
  speed and direction. STRETCH mode plays the loop in slices.
- **Delay:** the chance of input entering the delay is adjustable. Diffusion, clock changes in octaves, reverse and
  sample-rate reduction.
- **Grains:** read from the delay, with pitch shift, reverse and repeat.
- **Reverb:** a hall reverb with an octave-up option.

The loop can be routed into the delay.

Dreamcatcher is inspired by the Chase Bliss MOOD MKII and the Old Blood Noise Endeavors Parting. It is an independent
project. It is not affiliated with or endorsed by either company and contains none of their code.

> [!NOTE]
> Read [Before you flash](https://opengp5.github.io/docs/get-started/safety/) first. Installing Dreamcatcher erases the
> presets and files of the firmware it replaces. Make a backup first.

## Install

- **With [OpenGP5 Launchpad](https://github.com/OpenGP5/Launchpad):** open **Flash** and choose Dreamcatcher.
  Launchpad also edits its presets.
- **In a browser:** use the [web flasher](https://opengp5.github.io/flasher/) in Chrome, Edge or Opera.
- **From a release:** download `GP-5_dreamcatcher.bin` from [Releases](https://github.com/OpenGP5/Dreamcatcher/releases/latest)
  and flash it with Launchpad (**Your own file**) or from the command line:
  ```bash
  python3 opengp5/tools/gp5tool.py flash GP-5_dreamcatcher.bin --sections all
  ```

Updating from an earlier version keeps presets.

<p align="center"><img src="docs/launchpad-presets.webp" alt="OpenGP5 Launchpad's Presets page with Dreamcatcher's presets and settings" width="820"></p>

## Controls

| Control | Function |
|---|---|
| **Turn PARA** | Select a setting. The screen shows its section and value |
| **Volume knob** | Change the selected setting. The knob takes over after a small turn, and the value is shown in gold |
| **Tap the foot switch** | Catch a loop, or release it |
| **Hold the foot switch** | While a loop plays: overdub until released (`DUB`). Without a loop: freeze the wet channel (`FRZ`) |
| **Click PARA** | Save to the active preset (`SAVED P3`). On PRESET with another slot highlighted: load it, or save to it if it is empty. On TUNER: open the tuner |
| **Hold PARA 3 s** | Turn the effect on or off. The loop is kept. When off, the output is the dry signal |

The LEDs are violet when the effect is on and dim red when it is off. The dot in the screen's header shows the LFO.

<p align="center"><img src="docs/screens.png" alt="Four screens: TIME, SCALE, FADE during an overdub, and DECAY at HOLD" width="640"></p>

## Settings

Seven sections, 34 settings: **MAIN** (preset, mix, clock, tempo sync, volume), **WET** (the delay), **GRAIN**,
**MOD** (the LFO), **COLOR** (crush and filter), **LOOP** and **REVERB**.

<details>
<summary><b>All settings</b></summary>

| Section | Setting | Range |
|---|---|---|
| MAIN | PRESET | Slots 1–8. Highlight one with the knob, load it with a click of PARA. `P3` is active, `P3*` changed since saved, `3 EMPTY` nothing saved. A preset holds every setting and VOLUME, not on / off or a caught loop. The pedal starts on the last slot you loaded or saved |
| | MIX | dry only … both full (middle) … wet only |
| | CLOCK | 1.4 kHz … 44 kHz in musical steps. The engine's sample rate. Lower values give longer loops and delays, and more aliasing. Changing it while a loop plays shifts the loop's pitch in musical intervals |
| | SYNC | `FREE`, or `SYNC`: TIME, RATE, LENGTH (TAPE) and GRAIN become note values of BPM (`1/8.`, `1/4T`, `1 BAR` …), and the LFO follows the tempo. Only values that fit the tempo and CLOCK are offered |
| | BPM | 40 … 240, the tempo SYNC follows. SYNC and BPM are saved with each preset |
| | VOLUME | Output level |
| | TUNER | A click of PARA opens the tuner; press the foot switch or PARA to close it |
| WET | TIME | Delay time, 4 ms … 1.16 s at 44 kHz (up to 37 s at a lower CLOCK). With SYNC: 1/32 … 1 bar |
| | SMEAR | Diffusion and feedback: clean echoes … dense reverb |
| | TONE | Low-pass filter on the repeats. `OPEN` at the maximum |
| | CHANCE | Below noon: the chance per LFO cycle that something enters the delay. Noon: input always enters (`ALWAYS`). Above noon: plus a growing chance of feeding the old output back (`FB`, up to sound-on-sound) |
| | GLITCH | Below noon: the delay's clock at HALF, NORMAL or DOUBLE speed. Above noon: a growing chance (`RND`) that each LFO cycle picks a new clock and crush at random |
| GRAIN | GRAIN | Grain size, 6 ms … 186 ms at 44 kHz. With SYNC: 1/64 … 1/16 |
| | PITCH | Chance a grain is pitched to an interval of SCALE. With feedback, the pitch shift accumulates |
| | SCALE | OCT UP, OCT DN, OCTAVES, 5TH+OCT, HARMONY |
| | REVERSE | Chance a grain plays backwards |
| | STUTTER | Chance a grain repeats the one before it |
| MOD | RATE | LFO rate, 0.05 … 12 Hz; also how often CHANCE decides. With SYNC: 1/32 … 4 bars per cycle |
| | DEPTH | Modulation depth |
| | SHAPE | SINE, SQUARE, RAMP, SAW, RND SIN, RND SQR, ENV. With ENV, the input level opens the delay and CHANCE becomes SENSE |
| | MOD | TREMOLO or VIBRATO on the wet channel |
| COLOR | DISSOLVE | Below noon: sample-rate crush (LOFI). Noon: CLEAN. Above noon: the delay plays backwards, then at ½, ¼, ⅛ speed |
| | FILTER | Below noon: low-pass 150 Hz … 13 kHz. Noon: OPEN. Above noon: high-pass 20 Hz … 2.5 kHz |
| LOOP | MODE | TAPE or STRETCH |
| | LENGTH | TAPE: loop length, 1/16 … all of the memory (1.47 s at 44 kHz, 47 s at 1.4 kHz); with SYNC 1/8 … 4 bars. STRETCH: slice size |
| | SPEED / DRIFT | TAPE (SPEED): REV 4X … REV 0.5X, 0.5X … 4X. STRETCH (DRIFT): how fast the slices move, backwards … FROZEN (noon) … forwards |
| | LOOP LV | Level of the loop and of its feed to the effects |
| | FADE | Overdub: the level kept on each pass, `REPLACE` … 100 % |
| | ROUTE | What the wet channel processes: IN (the guitar; the loop in parallel), IN+LOOP, or LOOP |
| REVERB | DECAY | 0.3 s … 27 s; at the maximum, `HOLD` sustains the tail and mutes new input |
| | MIX | None … on top of the effect (middle) … the reverb alone. The dry guitar stays dry |
| | SIZE | Room … large hall. Changes glide |
| | PRE-DLY | 0 … 200 ms before the reverb starts |
| | MOD | Modulation of the tail |
| | SHIMMER | Octave-up feedback in the tail |

</details>

## Bluetooth and MIDI

<p align="center"><img src="docs/phone-remote.webp" alt="The phone remote with Dreamcatcher's presets and settings, in the dark and light themes" width="480"></p>

Dreamcatcher is a Bluetooth MIDI device. Connect to **OpenGP5** from a phone or tablet app, the
[phone remote](https://opengp5.github.io/remote/), or a Mac (Audio MIDI Setup › Window › Show MIDI Studio ›
Bluetooth). Connect from the app, not from the phone's Bluetooth settings. The same MIDI messages work over USB.

- **Program Change 0–7** loads presets 1–8 (an empty slot is ignored).
- **Control Change** sets one setting per controller, on any channel. Values 0–127 cover the setting's range. Only
  controllers undefined in the MIDI standard are used.
- Launchpad's presets and backups work over Bluetooth. Flashing requires USB.

<details>
<summary>Controller numbers</summary>

| CC | Setting | Group |
|---|---|---|
| 20 | Effect | Main |
| 21 | Mix | Main |
| 22 | Clock | Main |
| 23 | Catch | Loop (foot switch only, not set by MIDI) |
| 24 | Mode | Loop |
| 25 | Length | Loop |
| 26 | Speed | Loop |
| 27 | Loop level | Loop |
| 28 | Route | Loop |
| 29 | Time | Wet |
| 30 | Smear | Wet |
| 31 | Chance | Wet |
| 85 | Rate | Mod |
| 86 | Depth | Mod |
| 87 | Shape | Mod |
| 88 | Mod type | Mod |
| 89 | Dissolve | Color |
| 90 | Glitch | Wet |
| 102 | Filter | Color |
| 103 | Grain | Grain |
| 104 | Pitch | Grain |
| 105 | Scale | Grain |
| 106 | Reverse | Grain |
| 107 | Stutter | Grain |
| 108 | Tone | Wet |
| 109 | Fade | Loop |
| 110 | Freeze | Loop (foot switch only, not set by MIDI) |
| 111 | Overdub | Loop (foot switch only, not set by MIDI) |
| 112 | Decay | Reverb |
| 113 | Reverb mix | Reverb |
| 114 | Size | Reverb |
| 115 | Pre-delay | Reverb |
| 116 | Reverb mod | Reverb |
| 117 | Shimmer | Reverb |
| 118 | Sync | Main |
| 119 | BPM | Main |

</details>

## Version history

| Version | Changes |
|---|---|
| 1.6.0 | Tuner. Requires OpenGP5 1.1 |
| 1.5.0 | Bluetooth MIDI for presets and settings. USB audio. Fixed: the accuracy of the synced tempo. Requires OpenGP5 1.0 |
| 1.4.0 | Tempo sync: SYNC and BPM, with note values for TIME, RATE, LENGTH and GRAIN |
| 1.3.0 | Preset names on the pedal. Settings are OpenGP5 parameters |
| 1.2.0 | Grains with pitch, reverse and stutter. Overdub and freeze. Hall reverb. Twice the loop and delay time. Settings can be changed from a computer |
| 1.1.0 | New screen font |
| 1.0.x | First release: looper, wet channel, 8 presets |

Presets from earlier versions load unchanged. Presets from before 1.4 load with SYNC at FREE and 120 BPM.

## Build from source

Requires Python 3, and Docker Desktop on macOS or the 32-bit C library on Linux and WSL. See
[Set up your computer](https://opengp5.github.io/docs/platform/setup/).

```bash
git clone --recursive https://github.com/OpenGP5/Dreamcatcher.git
cd Dreamcatcher
opengp5/release/setup-toolchain.sh      # once: installs both compilers
./build.sh                              # -> build/GP-5_dreamcatcher.bin
python3 opengp5/tools/gp5tool.py flash build/GP-5_dreamcatcher.bin --sections all
```

Tests and tools that run without a pedal:

```bash
./test.sh                                                             # sound engine and screen tests
python3 opengp5/tools/run_effect.py . x out.wav --tone --set 10=240     # renders a test tone
python3 opengp5/tools/dsp_emu_check.py build/GP-5_dreamcatcher.bin      # runs the built DSP code in an emulator
```

`--set ID=VALUE` changes a setting. The ids are in `params.h`.

## Source files

The control processor runs the sound engine, the controls and the screen. The DSP runs the dry signal, the hall reverb and
the final mix. The dry signal has no added latency from the engine.

| File | Contents |
|---|---|
| `dsp/dream.h` | The sound engine (plain C, float), and the final mix on the DSP |
| `dsp/hall.h` | The hall reverb: an 8-line feedback delay network at half rate, on the DSP |
| `dsp/firmware.h` | The DSP half: sends the guitar to the engine, mixes what comes back with the dry signal, exact bypass |
| `dsp/link_words.h` | The audio link's words: the guitar to the control processor, the effect's share back |
| `nds32/engine.c` | Runs the engine in the audio link's interrupt, once per block |
| `nds32/controls.c` | The controls, settings, value texts and presets |
| `nds32/ui.c` | The 160 × 80 screen, drawn in bands |
| `nds32/firmware.c` | Connects the controls and screen to the platform; the LFO pulse |
| `firmware.json`, `params.h` | The manifest and the settings |
| `opengp5/` | The platform, a git submodule pinned to a tested release (1.1.0) |

<details>
<summary><b>Performance notes</b></summary>

- The DSP runs about 4–5 cycles per instruction. Its large and small RAM have the same speed. The hall reverb runs at half
  rate with per-block updates and uses about 36 % of the DSP (`dsp/hall.h`). At full rate it exceeded 100 %.
- The sound engine at its highest load used 106–108 % of the DSP and 64 % of the control processor. It runs on the
  control processor, over the audio link. This delays the effect by three blocks (about 4.4 ms).
- Dreamcatcher's 5 KB audio loop used 110 % of the DSP from flash and about 42 % from RAM (the `DC_HOT` macros in
  `dsp/dream.h`).
- The screen uses the platform's `gp5_draw_text` with Atkinson Hyperlegible Next. See
  [Text and fonts](https://opengp5.github.io/docs/platform/fonts/).

</details>

## Licence

MIT (`LICENSE`). The screen's lettering comes from OpenGP5 (Atkinson Hyperlegible Next, SIL Open Font License
1.1, in `opengp5/platform/nds32/fonts/`).

Not affiliated with or endorsed by Valeton, Chase Bliss or Old Blood Noise Endeavors. "Valeton" and "GP-5" are
Valeton's trademarks.
