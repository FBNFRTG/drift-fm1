# DRIFT changelog

## 1.1.1 — Session restore, audio and UI

- Restore the last session automatically after a silent idle pause: patch, edits, active pattern, global settings, page, octave and USB mode. HOME held at boot bypasses restore.
- Fix mixer Q15 to USB driver 24-bit conversion, correcting attenuated USB audio.
- Extend LFO to 180 seconds/cycle without changing existing rate values; add LOWPASS destination.
- Expose VEIL and REED on OSC1 as well as OSC2.
- GLO K4 parameter overlay with an outlined black popup and 800 ms timeout.
- Remove bar baselines. Preserve named patch/sample layout.
- USB host with SMK25 confirmed by user on 1.1.0; exact 1.1.1 hardware test pending.

## 1.1.0 — USB MIDI host

- Port USB device/host driver from felucca-bsp 1469240242ff4bd7a5d8b0fe4ea910cb3c894daa; retain MPL notices. Add GLO 2/2 CONNECTIONS, explicit DEVICE/HOST selection and status/name. Boot remains DEVICE; loader is host-disabled.
- Disconnect clears pending MIDI and held notes. Host requires external power; one class-compliant full-speed MIDI 1.0 device, direct or one hub.
- No internal BLE implementation: external computer/receiver required. Hardware keyboard compatibility remains pending.

## 1.0.1 — Arpeggiator and step overview

- ARP knob 1: Off / On / Latch; knob 4: 18 straight, dotted and triplet note divisions. Existing stored arp settings remain readable.
- Step editor shows 16 steps per window; knob 2 opens microsteps, another knob returns to overview without changing the cursor.
- Remove Impressum from main navigation; retain footer links.

## 1.0.0 — Performance and sequencer update

- SEQ groups all sequencer pages: Euclidean, quarter-note Steps with 16 microsteps, and overdubbing Tape Loop. 64 note events saved per patch; legacy patch/sample addresses retained.
- ARP provides 13 patterns, 1–4 octaves and latch independently of transport.
- EDIT holds both oscillators; all sources available on oscillator 2. Add sustained VEIL and REED.
- GLO selects global/patch tempo and scale; default global BPM 80. SELECT navigates pages, with patch tempo on HOME only.
- Filter moves to FX page 5. Updated diagrams and scale source labels.
- Backup v2 includes saved patterns, imports v1 by clearing the absent pattern banks. Site-wide navigation and rewritten manual.
- Actual hardware performance and update verification remain pending.

## 0.9.7 — Backup catalogue fix

- Decouple saved-bank backup capture from Felucca live-project serialization, whose fixed payload is too small for DRIFT’s parameter count and also rejects CHAOS above 127. Live-project object 0 is intentionally empty and cannot be imported.
- Keep patch/sample/settings storage unchanged; accept archives from DRIFT 0.9.6 and 0.9.7.
- Distinguish device status 2 (legacy capture failure), status 3 (busy), other device errors and truncated responses.
- Add actual C firmware tests reproducing the old capture failure and covering all factory patches with extended CHAOS.


## Web tools — 1 December 2026

- Add USB Backup & Restore for saved patch banks, settings/favourites and three sample slots.
- Version-locked JSON format, object/CRC validation, explicit replacement confirmation, read-back verification and stop-on-error.
- Firmware 0.9.6 and WASM binaries unchanged.
- Add mocked protocol tests including interrupted restore/retry, empty slots and malformed files. Hardware test pending.

## 0.9.6 — Musical sequence TIME

- Replace previous swing/jitter/clustering with progressively activated rhythmic pairs on a 1/32 grid: straight and dotted lengths, short subdivisions and rests.
- TIME 0 retains original Euclidean starts and duration. Higher intensity creates stronger short/long contrast; pitch and probability stay independent.
- Draw per-event note lengths in the piano roll. Repeat the generated loop exactly, preserving playback position on edits.
- Existing storage, patches and samples are unchanged. Patches with TIME above zero intentionally use the new rhythm.
- Add exhaustive bar/count/intensity tests plus live transport, gate duration and persistence checks.

## 0.9.5 — Sustained, breathy pads and drones

- Append BOWED and AIR to WAVE. Continuous filtered excitation feeds a harmonic string/body, with a little filtered exciter mixed in for breath and friction; no initial strike is used.
- GLO 1: WAVE, TEXTURE, SOFT, LEVEL for these two sources. Common ADSR controls attack, sustain and release. Three voices, existing engine memory.
- Add HUSHED BOW, BREATH VEIL, HOARSE TIDE and SLOW HAZE: slow attacks, long releases, gentle tape warmth and slow sequences.
- Expand patch list capacity to include the full bank and all favourite duplicates.

## 0.9.4 — String and resonator sources

- Append STRING and RESONATOR to oscillator 1 WAVE, preserving waveform IDs 0–9. Reuses Felucca’s MIT DaisySP-derived Karplus-Strong and modal DSP in the existing engine memory.
- GLO 1: WAVE, MATERIAL, DAMP, LEVEL for these sources. More DAMP makes the body shorter/darker. Filter, ADSR, oscillator 2 and effects remain available.
- Three voices for physical sources; eight for existing analog sources. The models use a plucked/struck exciter, so long ADSR attacks can soften or hide the initial strike.
- New factory patches appended: SOFT STRING, DUST HARP, WOOD KEYS, GLASS BODY.
- Patch record size, flash layout and all previous patch IDs remain unchanged. New waves require 0.9.4; earlier releases cannot reproduce them.

## 0.9.3 — Tape character

- SAVE layout: three knob labels in a horizontal row, patch name below, then HOME: CANCEL and SAVE: STORE side by side.
- FX 3/4: TAPE soft saturation, slow WOW, faster FLUTTER, and WARMTH (gentle saturation, high-frequency damping and subtle independent pitch drift). Stereo processing after delay/reverb and before master volume; smoothed controls; all-zero bypass.
- Existing Misc controls move to FX 4/4.
- Four appended factory patches: VELVET TAPE, WORN CLOUD, DUST BASS, FELT ECHO. Existing factory patch IDs stay fixed.
- Four unused FM3 fields plus spare record byte 141 mark new saved values. Record size and flash addresses are unchanged. Old records load all four controls at zero.

## 0.9.2 — Free-running LFO and random patch names

- New notes no longer restart LFO phase or fade, including existing patches.
- SAVE: turn KNOB 3 for another ambient-style name. KNOB 1/2 still edit it; SAVE stores it with the usual overwrite confirmation. Name generation does not change the musical random stream.

## 0.9.1 — Display corrections

- Delay Time bar follows ascending duration rather than stored enum IDs. Audio and saved values are unchanged.
- Webplayer keys restore their narrower width; both rows fit within the keybed on desktop and mobile.

## 0.9 — Sequence variations and reorganised effects

- DIR: ROOT plus nine movement families with seven ranges each (UP, DN, UD, DU, BOUNCE, OUT, IN, PEDAL, WALK). Old direction values retain their meaning.
- INTERVAL: fixed scale intervals plus 3rd/4th, 3rd/5th, 4th/5th, 2nd/3rd, TRIAD (stacked thirds with octave return), 5th/4th, octave/3rd and 3rd/4th/5th. These are melodic steps in the selected scale, not simultaneous chords. New sequences wrap within the selected note range.
- CHAOS: 0 keeps the ordered pattern; 1–999 select independently seeded permutations. The number selects a variation, not an intensity. Identical pitches cannot become different through shuffling alone.
- FX 1 DELAY: Delay %, Time, Feedback, Type.
- FX 2 REVERB: Reverb %, Size, Type, Tone.
- FX 3 MISC: Chorus, Damp, Motion, Level.
- Delay Time is ordered from short to long, with straight, dotted and triplet values up to 4 bars. Durations are now realised rather than clipped to the buffer. Long delays reduce the delay-line sample rate and therefore sound darker. At 40 BPM, 4 bars = 24 seconds per delay interval / reverse segment.
- Tone now shapes the reverb input; Damp controls the reverb tail. The former stored delay Tone value becomes Reverb Tone. Delay feedback colour is fixed at its former default.
- Patch and sample addresses and 192-byte patch record size are unchanged. CHAOS values above 127 use previously unused record bytes. Old patches load, but nonzero Chaos patterns and FX colour can sound different. Downgrading cannot reproduce the new options.
- FM-1 identity stays FM-1_983; firmware, WASM and installer version 0.9.6.

# 0.8 — 2026-10-23

Dedicated DRIFT identity FM-1_983 in the package, running firmware and update loader. Release builds retain this identity. Self-hosted project website, complete source downloads, English manual, release manifest and checksums. Synthesis, patch layout and sample storage unchanged from 0.7.

# 0.7

User-facing presets renamed to patches. Same-name saves ask before overwriting (No by default); HOME on the patch list asks to delete, KNOB 1 toggles Yes/No, HOME confirms. User slots are reused; factory deletion is a persistent hide marker, and factory overwrite makes a user copy. Existing flash sectors and record layout preserved; old patches migrate new FX defaults only.

Third FX page: Classic/Ping Pong/Reverse delay; Room/Spring/Hall/Space/Shimmer/Submarine reverb; delay tone and reverb motion. Genuine reverse grains, stereo alternating echoes, octave-up/down pitch shifting and distinct ambient hall voicings. Extra DSP buffers remain within the FM-1 pool budget.

# 0.6.1

Align OCT with preset name on the footer baseline.

# 0.6

Added AIR & SALT as factory preset 21, inspired by spectral/envelope analysis of the user-provided recording. Existing preset IDs and sample layout unchanged.

# 0.5

Octave LEDs with three brightness levels and on-screen OCT label; assignable LFO target (volume, delay send, oscillator 2 pitch/detune) and independent filter depth; vertically centered preset labels.

# 0.4

Buffered display with changed-strip updates; SCL page 2 scale LEDs and key gating; 80 BPM default; GLO page 2 independent oscillator with OFF as first WAVE; oscillator 1 LEVEL; three dual-oscillator presets. Existing sample layout and saved preset records preserved.

# DRIFT changes against Felucca

Base: https://github.com/hugelton/Felucca
Commit: 5738617968a22b5d4c0d3470cfcc95559052f446 (v1.6.1)
Engines base: https://github.com/hugelton/Felucca-Engines
Commit: c46e0086f69bdc26df1cd144dca9e683cc4531dd

DRIFT additions and modifications, 2026-10-20:

- `drift_seq.c`: allocation-free single-part generative note scheduler with bounded
  scale pool, fixed-point event phases, per-event chance and four mutation controls.
- `drift_ui.c`: monochrome screen, factory and user list, duplicated favorites at
  the top, REC favorite toggle, safe new-slot SAVE AS using upstream name entry.
- `seq.c`: replace chain/step playback dispatch with DRIFT scheduler, route incoming
  MIDI to part zero, reset generator at transport start.
- `core.h`, `params.c`: append sixteen parameters before engine parameters; retain
  the extensible preset format and 16-byte track alignment. Ten generator fields
  and six saved space/tempo fields.
- `ui.c`, `ui_input.c`, `ui_draw.c`: DRIFT entrypoints and splash; root and scale
  become part of the saved sound.
- `main.c`: initialize the single-part ambient instrument; mute unused legacy parts.
- `project.c`: disable session autosave and restoration for this reduced interface.
  Existing Felucca autosave sectors are left alone.
- `firmware/engines/src/eng_analog.c`: replace the factory bank with sixteen ambient
  patches. Synthesis code unchanged; MIT license retained.
- `web/emu/felucca_web.c`: compile the new UI into the existing real-firmware emulator.
- `web/emu/index.html`: monochrome DRIFT presentation, quick controls, instructions,
  separate browser storage namespace and a guard against an unsupported sample rate.
- Tests: `tests/drift_test.c`, `web/emu/drift_test.mjs`.

Legacy engine code and firmware storage structures remain in the source for build
and format compatibility, although the DRIFT interface offers one analog part only.
The former Felucca UI remains as unreachable source behind DRIFT entrypoints and is
largely removed by compiler dead-code elimination. This is intentionally a small,
reviewable fork of proven hardware/audio infrastructure, not an independently
rewritten board support package.

The upstream build scripts and artifact filenames remain unchanged. The delivered
firmware package is renamed for distribution. No hardware validation has been done.

All original notices are preserved. The combined work is GPL-3.0-only; dependencies
retain their respective MIT, Apache-2.0 and OFL licenses.

## 0.2 — 2026-10-21

- Deterministic Euclidean 16th-grid generation. All note, velocity, timing and
  probability decisions are frozen until a pattern-setting change. No loop-end mutation.
- Loop length is 1–16 bars of 4/4, factory default 4 bars. All pattern parameters
  invalidate the cached pattern; synth parameters do not.
- Four horizontal parameter columns, page counter, piano roll on both SEQ pages,
  ADSR curve and vertical bars for both FX pages. GLO now opens oscillators.
- Six 40-KiB sample slots at 0xA0000..0xDBFFF, new DMP2 magic. Old sample content
  is not migrated. SLICE disabled; user-preset sectors remain outside this region.
- Analog WAVE adds SAMPLE 1–6, IMA decoding, full resonant SVF, envelope and effects.
  Guard voice state when switching wave types; fix sample slot indexing for slots 5/6.
- New minimal sample uploader with explicit device/port selection and firmware check,
  root note and loop selection, resampling/downmixing, bounded encoding, acknowledged
  block writes and CRC commit. Optional browser-local slots for the WebAssembly player.
- Native, WASM and JavaScript protocol/codec tests; screen snapshots rendered from C.

## 0.3
- Page titles, full scale names, filter bars, three overlaid LFO curves and phase marker.
- ARP = SEQUENCE 1, SEQ = SEQUENCE 2; Direction / Interval / Chaos / Time.
- Root-only zero state, deterministic shuffle and timing clusters; edits preserve transport position.
- SELECT low-pass and ALGORITHM reverb with 500 ms overlay; stronger reverb send.
- Three 80 KiB samples (DMP3 headers), English uploader and browser sample storage.
- Bundled USB-MIDI firmware installer, SHA-256/size/model checks, resume and recovery link.

### 0.3 maintenance
- BPM restored to top-right header above divider.
- Appended WARM SUB: mono octave-sub bass, low-pass, mild saturation, low reverb, bass sequencer range. Existing preset IDs unchanged.

- Shifted middle-page content upward by 20 display pixels on all pages, including graphs and value overlays; header and footer retained.

- Larger lower graphs, six preset rows; SELECT tempo, ALGORITHM low-pass with response diagram; oscillator and decoded sample waveform previews on GLO.
