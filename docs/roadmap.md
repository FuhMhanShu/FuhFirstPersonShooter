# Roadmap – NACHTSIGNAL

Ziel: eigenständiger atmosphärischer Einzelspieler-Shooter als grafisch hochwertige Vertical Slice (15–30 Minuten). Fiktive Station, fiktive Ausrüstung und Gegner; keine Nachbildung eines bestehenden Spiels. Desktop zuerst, Browser/Pi gesondert bewerten.

| ID | Schritt | Abnahme |
| --- | --- | --- |
| FPS-00 ✅ | Gerüst, eigenes Testlevel, CI | Projekt validiert, Build/CTest, echter Screenshot des Players |
| FPS-01 | Ego-Steuerung | flüssige Bewegung, Kollision, Sprint/Ducken, Input-Tests |
| FPS-02 | Fiktive Waffen und Treffer ([02A: Impulsgerät-Zustand und HUD](concepts/pulse-device.md), [02A.2 Audiofeedback](concepts/device-audio.md), 02B Treffer, [02C Primäraktion](adr/004-engine-pin-primary.md)) | deterministisches Spielzustandsmodell, Treffer/Fehlschlag, Nachladen, Tests |
| FPS-03 | Ego-Ansicht und HUD | sichtbare Hände/Ausrüstung, Fadenkreuz, HUD, reproduzierbarer Screenshot |
| FPS-04 | Animation | nachvollziehbare Übergänge, Marker und visuelle Abnahme, vorhandene APIs zuerst |
| FPS-05 | Gegner | Navigation, Zustände, fiktive Angriffe, Gewinn/Verlust per automatisiertem Playthrough |
| FPS-06 | Trefferreaktion/Physik ([06A: sichtbare Abschaltung](concepts/sentry-combat.md#fps-06a-sichtbare-abschaltung)) | wiederverwendbare Schnittstellen, reproduzierbarer Test |
| FPS-07 | Visuelles Level und Audio ([07A/B/C: Terminal, Paneele, Portalrahmen und Beleuchtung](concepts/station-design.md)) | konsistente Materialien, Licht, Nebel, Klänge, Mission und Screenshot-Serie |
| FPS-08 | Performance und Plattformen | Benchmarks, Bildprüfung, Linux/Windows/macOS-Builds; keine FPS-Garantie ohne Hardwaremessung |
| FPS-09 | Projektvorlage und Vertical Slice ([09A/B: Signalbergung und Wächter](concepts/signal-recovery.md)) | Spielfluss, Neustart, Speicherstand, Tutorial, Endzustände, Release-Checkliste |

FPS-00 ist per PR #2 und [CI-Lauf](https://github.com/FuhMhanShu/FuhFirstPersonShooter/actions/runs/53162431107) abgenommen (Standardqualität, 960 × 540). FPS-07A/B: PR #9/#12 gemerged, Standard-/High-Aufnahmen visuell geprüft. FPS-02B/03A und 07C: #13–#15 gemerged, sichtbare High-Aufnahme und Treffer/Missionsabschluss geprüft. FPS-06A: vorhandener Despawn-/deathModel-Pfad; CI und visuelle Abnahme offen. Upstream geprüft: Engine main 267dbe8 (Horden/Wegfelder/Startcache), Graphics 7dfe69e und Core c4995a6; beibehalten wird für diesen Schritt Engine 2310bfb bis zum getesteten Pin-Update. Weitere Schritte offen bis PR-Abnahme. Kein Multiplayer und keine vollständige kommerzielle Veröffentlichung im ersten Zielumfang.

FPS-06A: #16 gemerged; FPS-02C: Primäraktion und isoliertes Pin-Update auf #307-Merge, Spiel-CI und Sichtprüfung noch offen. #311 ist gemerged, Übernahme der neueren Grafik-Pins erfolgt separat.

FPS-09B: Wächterfreigabe in Mission 01 über vorhandene Engine-Regeln; #18 ist Voraussetzung, unveränderter Engine-Pin. Vollständige Spiel-CI und Sichtabnahme ausstehend; keine längere Vertical Slice oder Spieler-Schadenssimulation behauptet.
