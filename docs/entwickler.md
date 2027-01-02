# Entwickler-Dokumentation

`engine.commit` enthält den festgepinnten Engine-Stand. `tools/build.sh` holt diese Revision in einen dedizierten Checkout; lokale Engine-Arbeit nicht überschreiben. CMake ab 3.20, C++17.

```sh
bash tools/build.sh -DFUHGL_LINUX_BACKEND=EGL
ctest --test-dir build --output-on-failure
FUHGL_BACKEND=surfaceless EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 \
  ./build/fuh_first_person_shooter . --level station --quality standard --pick walk:preview-anchor --size 960x540 --screenshot smoke.ppm
```

Player und Editor nutzen denselben Host; Editor: `./build/fuh_first_person_shooter --editor .`.
Linux CI führt Datenprüfungen und einen echten Render-Smoke aus. GPU-Messung, Windows/macOS und visuelle Abnahme werden separat ergänzt. Die Mission ist der normale Einstieg; das bisherige Stations-Testlevel bleibt unter `--level station` verfügbar.

## Audio-Prüfung

Die CI nimmt echte Spielausgabe per `--audio device-smoke.wav` auf, prüft Cue-Zähler und PCM-Daten. [Soundkonzept](concepts/device-audio.md). Die letzte Upstream-Prüfung am 01.01.2027 ergab Engine main `3653a54` (relative Maussteuerung), Grafik main `7dfe69e`, Core main `c4995a6` (Pointer Lock). Die aktuelle Spiel-Pin-Kombination bleibt bis zum separaten geprüften Update unverändert; die Audio-API war bereits darin vorhanden.

## Upstream-Prüfung (01.01.2027)

- FuhGameEngine main: `43f035ed811c270a33f63f419034a5da01d92bd0` – entspricht dem Spiel-Pin. CIN-Zwischenszenen bereits enthalten; für Missionen später nutzen.
- FuhGlGraphics main: `7dfe69e4031e9634358bc7e568c9505d6d7f49e4` – identisch mit dem Grafik-Pin.
- FuhGLCore main: `2e3d0b40dc4c1d09cab72ea8a1247c07a22ecc06` – ein Commit vor dem eingebundenen Stand, API-Vergleich meldet keine Dateiänderungen. Kein Update erforderlich.
- FPS-00: tatsächliches Standard-Renderbild und Smoke bestanden, keine GPU-Leistungsabnahme.

- FPS-07A: unveränderte Pins; erneute Prüfung am 01.01.2027: Engine main a917668 (Ego-Pitch, Mausfang, Sprint), Grafik main 7dfe69e, Core main c4995a6. FPS-01-Pin-PR #10 ist inzwischen gemerged; die Station wird auf dem kombinierten Stand erneut getestet. Stationsmodell verwendet nur bereits verfügbare APIs.
- `station_models_test` prüft die CPU-Meshdaten. Der CI-Smoke erzeugt zusätzlich `station-high.png` (1280 × 720, Qualität angefordert: high, tatsächliches Profil anhand Log prüfen). Keine Leistungsabnahme per Software-GPU.

- Der feste Aufnahmeweg ist vom normalen Eingangsportal abgeleitet. `tests/check_frame.py` prüft die tatsächliche Bildgröße und einen Mindestanteil an Cyan-Pixeln außerhalb der HUD-Bänder. Schlechte Frames werden trotzdem als CI-Artefakt gespeichert.

- FPS-07B: `station_lighting_test` prüft die einmalige Registrierung vorhandener Engine-Punktlichter und die Leveltrennung. Farbwirkung anhand der CI-Aufnahmen bewerten; keine GPU-Leistungsabnahme.

- FPS-09A: separate Spielmission `--level signal-recovery`; `signal_recovery_mission` prüft die tatsächliche Engine-Regellogik. CI durchläuft die Zonen zusätzlich im Player, mit `mission-clear.png` als Abschlussbild. Upstream erneut am 01.01.2027 geprüft: Engine main d8eec82 (Duck-Kollisionsprofil hinzugekommen), Grafik und Core unverändert gegenüber a917668/c4995a6; der gemergte FPS-01-Pin a917668 wird verwendet, Ducken bleibt bis zu seiner vollständigen Integration separat.

- FPS-03A: [Stationswächter](concepts/station-sentry.md) im getrennten `sentry-lab` mit reproduzierbarem echten Player-Smoke und CPU-Tests. Gegnerkampf noch nicht verbunden.

- FPS-02B: [Blickabfrage und Impulstreffer](concepts/sentry-combat.md), [Engine-Pin ADR-003](adr/003-engine-pin-eye-aim.md). Testlevel und tatsächlicher Player-Smoke prüfen bestätigte Deaktivierung durch drei Impulse.

- FPS-07C: Portalaufsatz-Mesh und unabhängige Lichtpläne für Station, Signalbergung und Wächterlabor. Echte Standard-/High-Aufnahmen plus Mission-/Treffer-Smoke sichern die Integration.

- FPS-02C (02.01.2027): [ADR-004](adr/004-engine-pin-primary.md). Die neue Engine-Primäraktion nutzt dieselbe Zustandsmaschine wie F; die CI kombiniert beide Eingaben im Wächterlabor. Physischer Mausfang bleibt eine Hardwareabnahme.

- FPS-09B (02.01.2027): [Signalbergung mit Wächter](concepts/signal-recovery.md). Vorprüfung: Engine main `0fc4f170990e137682b889d6464b546ebcbcf41f`, Graphics main `3582e34931be942a9a5654fa630e921840695650`, Core main `a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7`. Der separat geprüfte #18-Pin `7969520d3776308eb6061986e6a69cf9208c4154` enthält bereits alle benötigten APIs (VariableRequest, EyeAim, zone_stay); keine Grafik-/Core-/Bullet-Übernahme. CI prüft die tatsächliche Blockade und den Missionsabschluss. Die lokale Entwicklungsumgebung war bei Implementierung nicht verfügbar; vollständige Tests und Player-Renderings laufen in CI, visuelle Abnahme separat.

- FPS-03B: [KAL-6-Fadenkreuz](concepts/device-reticle.md), [ADR-005](adr/005-engine-pin-reticle.md). `device_reticle_test` prüft das tatsächliche RGBA-Bild, Layout, Transparenz und Klickdurchlässigkeit. `check_reticle_frame.py` prüft alle vier Arme in Standard-/High-/Missions-Aufnahmen und die Abwesenheit auf dem Endbanner; der bestehende Stationstest zählt ausdrücklich keine Fadenkreuzpixel. Hardware und vollständige Sichtprüfung bleiben eigenständige Abnahmen.

- FPS-05A (02.01.2027): [Alarmfeld und Schutzanzug](concepts/signal-recovery.md#fps-05a-aktives-alarmfeld-und-schutzanzug). Upstream main geprüft: Engine `8b4c5aa6df98a49ed84b15e645a7a57e8b0cb32d` (parallele Cinematic-/Benchmark-Arbeiten), Graphics `3582e34931be942a9a5654fa630e921840695650`, Core `a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7`. Spiel-Pin `eb5e24040d07dbbcbbbd55e98430144bb8d74c26` enthält alle nötigen APIs und bleibt unverändert. CI prüft die tatsächliche Niederlage (Schutzanzug, nicht Timer), Marker-Unterdrückung und den weiterhin möglichen Sieg.

- FPS-09C (02.01.2027, Vorbereitung): der bestehende Missionstest erzeugt den tatsächlichen Raum-/Portalgraphen mit `project::generateLevelDungeon`, prüft Erreichbarkeit und Platzierungen und protokolliert die Raumkoordinaten. Engine main `b890d48821739f204a5bfd1bda30c6c89e9a8ef1` geprüft; die parallelen Szenen-/Benchmark-Änderungen sind hierfür nicht erforderlich, unveränderter Spielpin `eb5e24040d07dbbcbbbd55e98430144bb8d74c26`. Graphics `3582e34931be942a9a5654fa630e921840695650`, Core `a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7` jeweils identisch zu main, keine Abhängigkeitsänderung. Routine-Test der vorhandenen Generierung, kein neues Verfahren/Asset. Danach erweitert der Missionsinhalt die Route um zwei eigene Stationen und eine neue Extraktion. Bestehende Engine-Lampen/Trigger/HudStock, keine zusätzlichen Abhängigkeiten. End-to-End-CI prüft die tatsächliche Bergungsroute, nicht nur simulierte Zonen. Dauerabnahme bleibt offen.

- FPS-03C.1 (02.01.2027): [ADR-006](adr/006-engine-pin-view-model.md), Übernahme des vollständig grünen Engine-#327-Merges, kein neues Spielmodell. `test_pin` verifiziert zusätzlich, dass die aktuelle Revision im Herkunftsinventar verlinkt ist. Alle bestehenden Game-/Player-Regressionen laufen mit dem neuen Pin.

- FPS-03C: eigenes 3D-Instrument mit zwei Schutzhandschuhen über die bereits geprüfte Engine-Schnittstelle `HudViewModel` ([Konzept](concepts/device-view-model.md)). `device_model_test` prüft deterministische Geometrie, Indizes, Normalen, Grenzen, Farb- und Handschuhanteile sowie Budget (564 Dreiecke). `check_device_model_frame.py` vergleicht tatsächliche Standard- und High-Player-Aufnahmen mit identischen Aufnahmewegen ohne HUD; die bisherige cyanfarbene Stationsprüfung zählt weder Zielmarke noch Ego-Modell. Keine geänderte Spiellogik, Animation oder Abhängigkeit.

- FPS-04A (02.01.2027): [Impuls-/Ladeposen](concepts/device-poses.md) – direkt aus `PulseDevice` abgeleitete Modellframes und FigureView-Blickwinkel. Upstream/Pins im Konzeptnachweis verglichen, bleiben unverändert. `device_pose_test` prüft alle Tickgrenzen, `device_model_test` alle 12 Frames; echte Player-CI vergleicht Impuls, Ladung und Rückkehr gegen die Standbilder aus #32. Lokaler Executor aktuell offline; finale Tests in CI.

- FPS-09D (02.01.2027): [ADR-007](adr/007-engine-pin-fresh-run.md), Engine #329 vollständig grün, gezielt nachgetestetes macOS. Der Player startet eine neue Kampagne auf der regulären Manifest-Startkarte, nicht zwingend auf einer diagnostischen `--level`-Auswahl. Darum wird `signal-recovery` normaler Einstieg; die bisherigen Stationstests erhalten explizit `--level station`. `signal_recovery_mission` prüft frische Zustände/Marker, `check_restart_frames.py` echte Neustart-Logs und vollständige Framegleichheit nach Sieg bzw. Verlust. Lokaler Executor offline, finale Tests in CI.
