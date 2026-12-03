# DRIFT 1.1.0 validation

1.1.0 adds opt-in USB MIDI host mode. The production host driver passes the SIE/register model tests in host, USB-audio, product-name, device-only and loader configurations under AddressSanitizer and UndefinedBehaviorSanitizer (leak detection disabled). Coverage includes enumeration, descriptor validation, direct/hub MIDI, unsupported devices, reconnect, queue pressure, output ACK/NAK/timeout, mode switching, CDC/audio teardown and device/loader regressions. These are software simulations, not physical USB tests.

The native DRIFT integration test checks GLO page navigation, read-only host controls in the browser, and held-note cleanup on USB-session loss. Its actual CONNECTIONS framebuffer was inspected.
- Jieli firmware build: passed; image 405344 bytes, static RAM 62476 / 73728, pool 359836 / 368640. Firmware package includes stable FM-1_983 identity and update loader.
- Emscripten 4.0.18: actual firmware/display source compiled to WebAssembly.
- Native C tests: page navigation, global/patch tempo and scale, 240 BPM persistence, step/microstep editing, chord toggles and duration, all 32 pattern slots, tape next-pass playback, REC Off, overwrite monitoring/replacement, bounded 64-event pool, arp/latch and all 16 secondary sources including samples.
- Existing regression checks: patches/overwrite/delete, random names, free-running LFO, 18 delay/reverb combinations, delay bar, tape colour, physical synthesis, sustained models, deterministic musical timing and scale/interval bounds.
- Actual C editor + JavaScript backup: upload, capture, erase, full restore, CRC and exact returned content including new pattern banks. Mock protocol also tests malformed archives, transport errors, empty slots, legacy v1 migration and reconnect/retry.
- WebAssembly checks: deterministic playback, finite bounded audio, all three sample slots, modulation routes, octave LEDs, patch persistence across fresh instances, effects and six physical waves under held-key load.
- Simulated update and loader: package identity, records, install, interrupted transfer and recovery checks pass.
- Display frames rendered from the actual C implementation and inspected. Static site links and installer hashes checked when packaging.

Reproduce with `sh tests/run_usb_host_tests.sh` and `sh tests/run_tests.sh` after firmware and WASM builds. Historical tests have been updated only where controls intentionally moved. Tests use desktop simulation; they do not measure FM-1 real-time CPU load, physical display behavior, USB reliability or power-loss behavior.

## Hardware status

Not tested on a physical FM-1 here. USB host is experimental; direct battery-powered SMK-25 operation is unconfirmed. Verify VBUS/adapter requirements, enumeration, hotplug and audio under load on the real device. Boot always returns to USB DEVICE mode. Before publishing, verify update/recovery, dual physical-oscillator performance, long Tape recordings, USB backup/restore and saved user data on the device. Existing patch records/sample regions are retained; pattern banks repurpose four legacy project areas.
