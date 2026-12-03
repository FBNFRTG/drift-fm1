# DRIFT USB MIDI host integration

Imported from hugelton/felucca-bsp at 1469240242ff4bd7a5d8b0fe4ea910cb3c894daa; see CREDITS.md and LICENSES for provenance.

The hardware application enables FELUCCA_USB_HOST and FELUCCA_USB_HOST_NAME. The update loader forces host support off. Startup is always DEVICE; the mode is not written to flash. GLO page 2 / knob 1 selects DEVICE or HOST with the transport stopped. DEVICE provides computer MIDI, audio and update/backup access. HOST receives one class-compliant full-speed USB MIDI 1.0 device directly or via one hub level.

usb_host_task(fm1_ms) is serviced from the main loop, before usb_retry. Host notifications request a display refresh. MIDI uses the existing incoming event queue. A lost session marks that queue for discard and clears held-note/MIDI ownership via the existing overflow recovery; it releases all current track voices, including other input sources. Enumeration can briefly block main-loop controls. USB mode changes request a panic. No patch/sample data layout changed.

The browser build has no physical host capability; it shows the Connections page with read-only controls. Hardware status is not simulated as a successful connection.

Limits: one active MIDI device, 64-byte packets, 320-byte configuration descriptor, no low-speed devices, nested hubs, MIDI 2.0 or controller-specific SysEx. The FM-1 does not supply keyboard VBUS power. Use a suitable powered hub/adapter when necessary; a battery-powered keyboard may still need VBUS detection. Direct SMK-25 operation has not been physically verified. No Bluetooth implementation is included.

Validation: tests/run_usb_host_tests.sh exercises the production driver against a register/SIE model in five configurations, with ASan/UBSan. tests/drift110_test.c exercises UI navigation and session-loss cleanup. See VALIDATION.md. Real FM-1 USB timing, audio load and keyboard compatibility remain untested here.
