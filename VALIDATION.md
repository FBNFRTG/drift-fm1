# DRIFT 1.1.1 validation

1.1.1 adds session restore, USB audio level conversion, slow LFO rates, LOWPASS destination and parameter overlays. The 1.1.0 USB host was successfully tested by the user with SMK25. Exact 1.1.1 hardware testing is pending. The production host driver passes the SIE/register model tests in host, USB-audio, product-name, device-only and loader configurations under AddressSanitizer and UndefinedBehaviorSanitizer (leak detection disabled). Coverage includes enumeration, descriptor validation, direct/hub MIDI, unsupported devices, reconnect, queue pressure, output ACK/NAK/timeout, mode switching, CDC/audio teardown and device/loader regressions. These are software simulations, not physical USB tests.

The native DRIFT integration test checks GLO page navigation, read-only host controls in the browser, and held-note cleanup on USB-session loss. Its actual CONNECTIONS framebuffer was inspected.
- Jieli firmware build: passed; image 408256 bytes, static RAM 62540 / 73728, pool 359864 / 368640. Firmware package includes stable FM-1_983 identity and update loader.
- Emscripten 4.0.18: actual firmware/display source compiled to WebAssembly.
- Native C tests: page navigation, global/patch tempo and scale, 240 BPM persistence, step/microstep editing, chord toggles and duration, all 32 pattern slots, tape next-pass playback, REC Off, overwrite monitoring/replacement, bounded 64-event pool, arp/latch and all 16 secondary sources including samples.
- Existing regression checks: patches/overwrite/delete, random names, free-running LFO, 18 delay/reverb combinations, delay bar, tape colour, physical synthesis, sustained models, deterministic musical timing and scale/interval bounds.
- Actual C editor + JavaScript backup: upload, capture, erase, full restore, CRC and exact returned content including new pattern banks. Mock protocol also tests malformed archives, transport errors, empty slots, legacy v1 migration and reconnect/retry.
- WebAssembly checks: deterministic playback, finite bounded audio, all three sample slots, modulation routes, octave LEDs, patch persistence across fresh instances, effects and six physical waves under held-key load.
- Simulated update and loader: package identity, records, install, interrupted transfer and recovery checks pass.
- Display frames rendered from the actual C implementation and inspected. Static site links and installer hashes checked when packaging.

Reproduce with `sh tests/run_usb_host_tests.sh` and `sh tests/run_tests.sh` after firmware and WASM builds. Historical tests have been updated only where controls intentionally moved. Tests use desktop simulation; they do not measure FM-1 real-time CPU load, physical display behavior, USB reliability or power-loss behavior.

## Hardware status

Not tested on a physical FM-1 here. USB host is experimental; direct battery-powered SMK-25 operation is unconfirmed. Verify VBUS/adapter requirements, enumeration, hotplug and audio under load on the real device. Hold HOME during boot to bypass restoration and start in USB DEVICE mode. Before publishing, verify update/recovery, dual physical-oscillator performance, long Tape recordings, USB backup/restore and saved user data on the device. Existing patch records/sample regions are retained; pattern banks repurpose four legacy project areas.

## 1.1.1 focused checks

Native test: 180-second monotonic LFO and patch persistence; OSC1 VEIL/REED selection; overlay enable/value/timeout/disable and rendered frames; absent bar baselines; session restoration of patch, unsaved edits, active pattern, page, tempo/scale, octave and step/microstep cursor; no idle rewrites or writes during playback; backup restore invalidates the old session; a corrupted newest snapshot falls back to the prior valid A/B copy. USB driver test feeds the actual Q15-to-24-bit adapter and checks exact signed 16-bit stereo ring values. Host/device/loader regression runs with ASan/UBSan, including the 48 kHz-enabled configuration.

Session commits require two seconds of silence after playback/notes/release tails stop. An abrupt power cut before a commit cannot be recovered; the last CRC-valid A/B snapshot is used. Transport, sounding notes, DSP tails and sample-exact position are not restored. The session snapshot is separate from the named-patch backup.
