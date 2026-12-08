# DRIFT USB MIDI host integration

Imported from hugelton/felucca-bsp at 1469240242ff4bd7a5d8b0fe4ea910cb3c894daa; see CREDITS.md and LICENSES for provenance.

The hardware application enables FELUCCA_USB_HOST and FELUCCA_USB_HOST_NAME. The update loader forces host support off. USB mode is restored from the session snapshot; hold HOME at boot to bypass restoration and start in DEVICE. GLO page 2 / knob 1 selects DEVICE or HOST with the transport stopped. DEVICE provides computer MIDI, audio and update/backup access. HOST receives one class-compliant full-speed USB MIDI 1.0 device directly or via one hub level.

usb_host_task(fm1_ms) is serviced from the main loop, before usb_retry. Host notifications request a display refresh. MIDI uses the existing incoming event queue. A lost session marks that queue for discard and clears held-note/MIDI ownership via the existing overflow recovery; it releases all current track voices, including other input sources. Enumeration can briefly block main-loop controls. USB mode changes request a panic. No patch/sample data layout changed.

The browser build has no physical host capability; it shows the Connections page with read-only controls. Hardware status is not simulated as a successful connection.

Limits: one active MIDI device, 64-byte packets, 320-byte configuration descriptor, no low-speed devices, nested hubs, MIDI 2.0 or controller-specific SysEx. The FM-1 does not supply keyboard VBUS power. Use a suitable powered hub/adapter when necessary; a battery-powered keyboard may still need VBUS detection. SMK25 operation was confirmed by the author with version 1.1.0; the exact cable/power setup was not specified. No Bluetooth implementation is included.

Validation: tests/run_usb_host_tests.sh exercises the production driver against a register/SIE model in five configurations, with ASan/UBSan. tests/drift110_test.c exercises UI navigation and session-loss cleanup. See VALIDATION.md. Real FM-1 USB timing, audio load and keyboard compatibility remain untested here.


## DRIFT 1.1.1

Session restore now retains the selected patch, unsaved edits, active pattern, tempo/scale, octave, page and USB mode. Stop, release notes, wait for their tails and then at least two seconds before powering off. Hard power cuts can lose changes not yet saved. Transport starts stopped; held notes, effect tails and exact playback position are not restored. HOME held at boot skips restoration. Named patches and sample storage remain unchanged; backup restore invalidates the old session.

GLO 1/2 K4 OVERLAY toggles the outlined parameter/value popup (800 ms). LFO rates extend to 180 seconds per cycle; LOWPASS is a new assignable target. VEIL/REED are available in OSC1 and OSC2. USB audio level conversion was corrected; use DEVICE mode for computer recording. Bar baselines were removed.

USB host with SMK25 was user-tested successfully in 1.1.0. Exact 1.1.1 hardware/audio testing remains pending.
