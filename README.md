# DRIFT

Version 1.1.1 adds session restore, corrects USB audio level, extends LFO timing and adds parameter overlays. The saved session restores USB mode; hold HOME during startup to force DEVICE mode. A powered hub/adapter may still be necessary with battery-powered keyboards; SMK25 USB host operation was confirmed by the author on version 1.1.0.

**An ambient instrument for M-VAVE FM-1.** Classic synth sounds, warm basses, pads and plucks, with a repeating generative Euclidean sequencer. Minimal monochrome interface, one sequencer track and eight voices.

By **Fabian Freitag**. Based on [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita / Hügelton Instruments.

[Project website](https://www.fbnfrtg.de/tools/fm1/drift/) · [Play in your browser](https://www.fbnfrtg.de/tools/fm1/drift/webplayer/) · [Install firmware](https://www.fbnfrtg.de/tools/fm1/drift/webplayer/install/) · [Manual](https://www.fbnfrtg.de/tools/fm1/drift/manual.html) · [Releases](https://github.com/FBNFRTG/drift-fm1/releases)

![DRIFT sequencer](web/site/assets/drift-sequence.png)

## Features

- Two oscillators; oscillator 2 starts with OFF. Classic waveforms and three user sample slots.
- ADSR envelope, resonant filter, assignable LFO and 80 BPM default tempo.
- Classic, Ping Pong and Reverse delay; Room, Spring, Hall, Space, Shimmer and Submarine reverb.
- Repeating Euclidean patterns: bars, note count, duration and probability; direction, interval, chaos and timing variations. Editing keeps the transport running.
- Root, scale and note range; optional scale LEDs and scale-only keyboard.
- Six-row patch list, favourites, save under a new name, overwrite confirmation and delete confirmation.
- Browser player, USB-MIDI firmware installer and sample uploader.

## Controls

| Control | Function |
| --- | --- |
| HOME / PATCHES | Patch list / select patch; HOME again opens delete confirmation |
| REC / SAVE | Favourite / save patch |
| EDIT | Oscillator 1 / oscillator 2 |
| GLO | Global/Patch BPM, Global BPM, Global/Patch scale / Connections |
| ENV / LFO | ADSR / modulation |
| FX | Delay / Reverb / Tape / Misc / Filter |
| SCL | Root, scale and range / scale LEDs and scale-only mode |
| ARP / SEQ | Arpeggiator / Euclidean, Step or Tape Loop |
| SELECT / ALGORITHM | Page navigation (Patch BPM on HOME) / low-pass filter |
| PLAY / OCT− / OCT+ | Transport / live keyboard octave |

See the [English manual](https://www.fbnfrtg.de/tools/fm1/drift/manual.html) or [detailed German notes](README-DRIFT.md).

## Install and release status

Release **1.1.1**, identity **FM-1_983**, update loader **ota-FM-1_983**. This identity stays fixed across versions.
Use the `.fwsc` attached to a GitHub release, or the website installer in desktop Chrome or Edge over HTTPS. Keep power and USB connected during installation.

Software build, native synthesis/persistence, WebAssembly and simulated update/loader checks passed for the supplied 1.1.1 binary. Physical installation, outgoing updates and recovery for this exact release still require verification on a real FM-1 before Firmware Hub submission. Earlier user-tested builds do not replace testing this package.

Existing patches with TIME above zero intentionally use the new rhythm; TIME 0 is unchanged. The 1.1.1 update retains the DRIFT 0.8 patch/sample storage layout. New CHAOS values use spare bytes; older firmware cannot reproduce all new settings. Nonzero CHAOS patterns and FX colour can change after this update. Other firmwares' projects and samples are not guaranteed compatible. Back up your data before updating or switching firmware.

## Samples

Three slots, each up to approximately 7.38 seconds, mono, 22,050 Hz; stored as 4-bit IMA ADPCM. The [sample uploader](https://www.fbnfrtg.de/tools/fm1/drift/webplayer/samples/) converts supported audio locally. Stereo is downmixed.

## Build and contribute

[Build instructions](BUILDING.md) · [Changes](CHANGES-DRIFT.md) · [Contributing](CONTRIBUTING.md) · [Publishing instructions](PUBLISHING-DE.md)

All engine sources are included directly. Internal `felucca` filenames and symbols are retained where they are build dependencies; they are not a separate product download.

## Licence and credits

DRIFT is distributed under **GPL-3.0-only**, with the third-party licences and notices documented in [LICENSING.md](LICENSING.md), [CREDITS.md](CREDITS.md), [LICENSE](LICENSE) and `LICENSES/`. Preserve these notices when redistributing.

Independent firmware; not affiliated with M-VAVE. [Impressum / Legal notice](https://www.fbnfrtg.de/impressum/).

## Patterns and backup

Step and Tape share a 64-event pool per patch. Step length is a quarter note with 16 microsteps. SAVE stores patterns with user patches. New backups include the four pattern banks and restore old 0.9.6/0.9.7 archives by clearing these new banks. The hardware backup tool requires firmware 1.1.1. The sample and patch addresses are unchanged; new pattern banks use the old unexposed project regions. Browser storage remains separate.


## DRIFT 1.1.1

Session restore now retains the selected patch, unsaved edits, active pattern, tempo/scale, octave, page and USB mode. Stop, release notes, wait for their tails and then at least two seconds before powering off. Hard power cuts can lose changes not yet saved. Transport starts stopped; held notes, effect tails and exact playback position are not restored. HOME held at boot skips restoration. Named patches and sample storage remain unchanged; backup restore invalidates the old session.

GLO 1/2 K4 OVERLAY toggles the outlined parameter/value popup (800 ms). LFO rates extend to 180 seconds per cycle; LOWPASS is a new assignable target. VEIL/REED are available in OSC1 and OSC2. USB audio level conversion was corrected; use DEVICE mode for computer recording. Bar baselines were removed.

USB host with SMK25 was user-tested successfully in 1.1.0. Exact 1.1.1 hardware/audio testing remains pending.
