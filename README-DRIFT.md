# DRIFT 1.1.1 — Bedienung und Update

Eine Spur, zwei Oszillatoren, drei Sample-Slots. Firmware und Webplayer verwenden denselben C-Code für Audio und Display. Standard: Global BPM 80 und globale Skala C minor.

## Neue Bedienung

| Taste | Funktion |
| --- | --- |
| SEQ | Sequencer-Seiten; letzte Seite wählt Euclidean / Step / Tape Loop |
| ARP | Arpeggiator: Off/On/Latch, Type, Octaves, Notes |
| EDIT | Oszillator 1 / Oszillator 2 |
| GLO | BPM Global/Patch, Global BPM, Scale Global/Patch / USB Connections |
| FX | Delay / Reverb / Tape-Klang / Misc / Filter |
| SCL | Root, Scale, Min, Max / Scale LEDs, Scale only |
| ENV / LFO | ADSR / Rate, Filter, Target, Depth |
| SELECT | Seiten vor/zurück; nur auf HOME und im BPM-Modus Patch: Tempo |
| ALGORITHM | Lowpass mit temporärer Filteranzeige |

HOME zeigt Patches; PRESETS wählt den Patch, REC setzt ein Favoritenherz. OCT transponiert die Live-Tasten, LEDs und Anzeige unten rechts zeigen die Oktave. MASTER regelt die Lautstärke.

## Sequencer

Euclidean: SEQ 1 regelt Takte (1–16), Notenanzahl (1–32), Dauer in Sechzehnteln und Wahrscheinlichkeit. SEQ 2 regelt DIR, INTERVAL, CHAOS und TIME. SEQ 3 wählt den Sequencer-Typ. Der Loop wiederholt sich identisch bis eine Einstellung geändert wird; der Abspielkopf läuft dabei weiter.

DIR bietet Auf/Ab, beide Richtungen, Bounce, Out, In, Pedal und Walk. INTERVAL folgt Skalenstufen, auch wechselnden Intervallen wie 3rd/4th und Triad. CHAOS 1–999 wählt feste Durchmischungen; 0 behält die Reihenfolge. TIME 0 verteilt gleichmäßig; höhere Werte erzeugen kurze, lange, punktierte Figuren, Unterteilungen und Lücken. Alle vier Regler auf 0 ergeben Grundtöne innerhalb des Tonumfangs.

Step: Ein Step ist eine Viertelnote mit 16 Microsteps. K1 wählt den Step, K2 den Microstep, K3 die Notenlänge (1–127 Microsteps), K4 die Gesamtzahl (1–64 Steps). Auf dieser Seite aktiviert oder entfernt jede gespielte Note den entsprechenden Ton an der Cursorposition. Akkorde sind möglich. K3 verändert alle Noten am Cursor. Die Piano Roll zeigt standardmäßig 16 Steps. Bei längeren Patterns folgt sie der Auswahl in 16er-Blöcken. Nur beim Drehen von K2 erscheint die Microstep-Ansicht des gewählten Steps. Ein anderer Knob schaltet zurück; die Microstep-Auswahl bleibt erhalten. Noten außerhalb eines verkürzten Loops bleiben gespeichert. Die Variationsseite entfällt; Sequencer Settings ist Seite 2/2.

Tape Loop: K1 REC, K2 Overwrite, K3 frei, K4 Takte (1–16). REC startet bei Bedarf PLAY. Noten und ihre gehaltene Dauer werden auf einem 1/64-Notenraster aufgenommen und ab dem nächsten Durchgang wiedergegeben. Overwrite Off ergänzt Noten. Overwrite On ersetzt während REC den jeweils durchlaufenen Abschnitt; der vorherige Durchgang wird einmal gehört, während er ersetzt wird. Ohne neue Noten wird der Abschnitt durch Stille ersetzt. REC Off lässt Playback und Live-Spiel weiterlaufen. Beim Patch-Laden wird REC ausgeschaltet.

Step und Tape teilen sich einen Speicher mit 64 Notenereignissen pro Patch. Jeder Akkordton zählt als Ereignis. Bei vollem Speicher erscheint eine Meldung. SAVE speichert das Pattern mit dem User-Patch; Patch-Wechsel verwirft ungespeicherte Aufnahmen. Factory-Patches starten mit leerem Pattern.

## Arpeggiator

ARP läuft unabhängig von PLAY im aktuellen BPM. K1 wählt Off, On oder Latch. K2: Up, Down, Up/Down, Down/Up, 11223344, 142434, 111222, 132435, Converge, Diverge, Pedal, Top, Random. K3: 1–4 Oktaven. Latch hält einen losgelassenen Akkord; der nächste Akkord ersetzt ihn. Auf On oder Off wechseln gibt gehaltene Noten frei. K4 Notes wählt gerade, punktierte (D) und triolische (T) Notenwerte von 1/32 bis vier Takten; Standard ist 1/8.

Die Zahlenmuster beziehen sich auf nach Tonhöhe sortierte gehaltene Noten. Kleinere Akkorde werden zyklisch verwendet. Tape nimmt die gespielten Eingangstasten auf, nicht die daraus erzeugten Arpeggio-Noten.

## Globale Einstellungen

GLO K1: BPM Global/Patch. K2 regelt ausschließlich globale BPM (40–240); im Patch-Modus ist der Wert grau und gesperrt. Dann stellt SELECT auf HOME das Patch-Tempo ein. Auf allen anderen Seiten navigiert SELECT.

K3: Scale Global/Patch. SCL zeigt den aktiven Modus. Root, Scale und Tonumfang werden entsprechend global oder im Patch bearbeitet. Globale Einstellungen bleiben bei Patch-Wechsel und Neustart erhalten. Im Global-Modus bleiben die ursprünglichen Patch-Werte für später erhalten. Scale LEDs und Scale only bleiben Patch-Parameter.

## Oszillatoren und Effekte

EDIT 1/2 und 2/2: Beide Oszillatoren bieten SAW, SQR, TRI, SIN, PWM, SYNC, SUB, SAMPLE 1–3, STRING, RESONATOR, BOWED, AIR, VEIL und REED. OSC 2 beginnt mit OFF; Tune und Level regeln Stimmung und Pegel. Seine Modellformung verwendet feste Einstellungen. OSC 1 bietet je nach Quelle Detune/Mix, Material/Damp oder Texture/Soft sowie Level.

VEIL ist ein dunkler, luftiger Resonator-Pad; REED eine weichere, heisere Saitenvariante. Für Drones: langsamer Attack, hoher Sustain, langer Release. Sobald einer der Oszillatoren ein physikalisches Modell nutzt, stehen drei Stimmen zur Verfügung; sonst bis zu acht.

| FX-Seite | Knob 1 | Knob 2 | Knob 3 | Knob 4 |
| --- | --- | --- | --- | --- |
| Delay 1/5 | Delay % | Time | Feedback | Type |
| Reverb 2/5 | Reverb % | Size | Type | Tone |
| Tape 3/5 | Tape | Wow | Flutter | Warmth |
| Misc 4/5 | Chorus | Damp | Motion | Level |
| Filter 5/5 | Cutoff | Resonance | Envelope | Drive |

Delay: Classic, Ping Pong, Reverse; bis vier Takte, auch punktiert/triolisch. Lange Delays klingen dunkler. Reverb: Room, Spring, Hall, Space, Shimmer, Submarine. Tape färbt den Klang mit Sättigung, Schwankungen und Wärme; dieser Effekt ist unabhängig vom Tape-Loop-Sequencer. Der LFO läuft über neue Noten und stille Abschnitte hinweg weiter.

## Speichern, Samples und Backup

Wiedergabe stoppen, SAVE drücken: K1 CURSOR, K2 LETTER, K3 RND NAME. HOME bricht ab, SAVE speichert. Gleicher Name fragt nach Überschreiben (Standard No). HOME erneut in der Patchliste öffnet Delete; K1 Yes/No, HOME bestätigt. 32 User-Patches, Namen bis 12 Zeichen.

Drei Sample-Slots: jeweils ca. 7,38 Sekunden mono bei 22.050 Hz, intern 4-Bit IMA ADPCM (80 KiB). Uploader wandelt lokal um; Stereo wird mono. Beide Oszillatoren können die Samples nutzen.

Backup für Firmware 1.1.1 sichert gespeicherte Patches, Step/Tape-Patterns, Samples, Einstellungen und Favoriten als JSON. Alte Archive aus 0.9.6/0.9.7 können importiert werden, leeren aber die neuen Pattern-Bänke. Unsaved Edits und Webplayer-Speicher sind nicht enthalten. Restore ersetzt alle abgedeckten Bereiche und prüft die zurückgelesenen Daten. Danach FM-1 neu starten. Bei Unterbrechung Backup behalten und Restore wiederholen.

Patch-Datensatzgröße und Sample-Adressen bleiben gleich. Pattern-Bänke nutzen die vier alten Projektbereiche 0x97000–0x9EFFF; DRIFT hatte diese nicht als Projekte angeboten. Alte Patches laden als Euclidean mit ARP Off. Andere Firmwares können diese Speicherbereiche überschreiben. Vor Updates sichern. Identity bleibt FM-1_983, Loader ota-FM-1_983.

## Veröffentlichung und Teststatus

Die mitgelieferten Softwaretests prüfen Synthese, neue Bedienung, Pattern-Speicherung, Backup und Updatepaket. Diese Version wurde hier nicht auf einem echten FM-1 getestet; insbesondere Dual-OSC-Auslastung, USB-Update, Display und Recovery am Gerät prüfen.

Website: https://www.fbnfrtg.de/tools/fm1/drift/

Quellcode: https://github.com/FBNFRTG/drift-fm1

Impressum: https://www.fbnfrtg.de/impressum/

Build: BUILDING.md. Lizenz/Credits: LICENSE, LICENSING.md, CREDITS.md.

## Externe Keyboards — neu in 1.1.1

GLO 2/2 CONNECTIONS, K1 USB MODE: DEVICE für Computer, USB-Audio, Installer und Backup; HOST für ein USB-MIDI-Keyboard. Vor dem Umschalten stoppen und Tasten loslassen. Der USB-Modus wird aus der letzten Sitzung wiederhergestellt. HOME beim Einschalten gedrückt halten, um ohne Wiederherstellung im DEVICE-Modus zu starten. Status und Gerätename werden angezeigt. Trennen einer USB-Verbindung löst gehaltene Noten.

HOST ist experimentell: ein class-compliant Full-Speed-USB-MIDI-1.0-Gerät direkt oder hinter einem aktiven Hub. Der FM-1 liefert keine 5-V-Versorgung für das Keyboard. Aktiven Hub/geeigneten versorgten Adapter verwenden. Kein Low-Speed, MIDI 2.0, mehrere aktive Keyboards oder verschachtelte Hubs. Erkennung kann die Bedienung kurz anhalten. Die genannten Keyboardmodelle wurden hier nicht am Gerät getestet.

USB-Host mit SMK25 wurde vom Nutzer unter 1.1.0 erfolgreich getestet; die genaue Stromversorgung wurde nicht angegeben. Falls es nicht erkannt wird, einen aktiven USB-Hub/versorgten Adapter verwenden. Bluetooth ist in dieser Version nicht ergänzt.


## DRIFT 1.1.1

Session restore now retains the selected patch, unsaved edits, active pattern, tempo/scale, octave, page and USB mode. Stop, release notes, wait for their tails and then at least two seconds before powering off. Hard power cuts can lose changes not yet saved. Transport starts stopped; held notes, effect tails and exact playback position are not restored. HOME held at boot skips restoration. Named patches and sample storage remain unchanged; backup restore invalidates the old session.

GLO 1/2 K4 OVERLAY toggles the outlined parameter/value popup (800 ms). LFO rates extend to 180 seconds per cycle; LOWPASS is a new assignable target. VEIL/REED are available in OSC1 and OSC2. USB audio level conversion was corrected; use DEVICE mode for computer recording. Bar baselines were removed.

USB host with SMK25 was user-tested successfully in 1.1.0. Exact 1.1.1 hardware/audio testing remains pending.
