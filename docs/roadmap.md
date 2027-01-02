# Roadmap – NACHTSIGNAL

Ziel: eigenständiger atmosphärischer Einzelspieler-Shooter als grafisch hochwertige Vertical Slice (15–30 Minuten). Fiktive Station, fiktive Ausrüstung und Gegner; keine Nachbildung eines bestehenden Spiels. Desktop zuerst, Browser/Pi gesondert bewerten.

| ID | Schritt | Abnahme |
| --- | --- | --- |
| FPS-00 ✅ | Gerüst, eigenes Testlevel, CI | Projekt validiert, Build/CTest, echter Screenshot des Players |
| FPS-01 | Ego-Steuerung | flüssige Bewegung, Kollision, Sprint/Ducken, Input-Tests |
| FPS-02 | Fiktive Waffen und Treffer ([02A: Impulsgerät-Zustand und HUD](concepts/pulse-device.md), [02A.2 Audiofeedback](concepts/device-audio.md), 02B Treffer, [02C Primäraktion](adr/004-engine-pin-primary.md)) | deterministisches Spielzustandsmodell, Treffer/Fehlschlag, Nachladen, Tests |
| FPS-03 | Ego-Ansicht und HUD ([03B: KAL-6-Fadenkreuz](concepts/device-reticle.md), [03C: Ego-Ausrüstung](concepts/device-view-model.md)) | sichtbare Hände/Ausrüstung, Fadenkreuz, HUD, reproduzierbarer Screenshot |
| FPS-04 | Animation ([04A: Impuls- und Ladeposen](concepts/device-poses.md)) | nachvollziehbare Übergänge, Marker und visuelle Abnahme, vorhandene APIs zuerst |
| FPS-05 | Gegner ([05A: Wächter-Alarmfeld und Schutzanzug](concepts/signal-recovery.md#fps-05a-aktives-alarmfeld-und-schutzanzug)) | Navigation, Zustände, fiktive Angriffe, Gewinn/Verlust per automatisiertem Playthrough |
| FPS-06 | Trefferreaktion/Physik ([06A: sichtbare Abschaltung](concepts/sentry-combat.md#fps-06a-sichtbare-abschaltung)) | wiederverwendbare Schnittstellen, reproduzierbarer Test |
| FPS-07 | Visuelles Level und Audio ([07A/B/C: Terminal, Paneele, Portalrahmen und Beleuchtung](concepts/station-design.md)) | konsistente Materialien, Licht, Nebel, Klänge, Mission und Screenshot-Serie |
| FPS-08 | Performance und Plattformen | Benchmarks, Bildprüfung, Linux/Windows/macOS-Builds; keine FPS-Garantie ohne Hardwaremessung |
| FPS-09 | Projektvorlage und Vertical Slice ([09A/B/C: Signalbergung, Wächter und Bergungsroute](concepts/signal-recovery.md)) | Spielfluss, Neustart, Speicherstand, Tutorial, Endzustände, Release-Checkliste |

FPS-00 ist per PR #2 und [CI-Lauf](https://github.com/FuhMhanShu/FuhFirstPersonShooter/actions/runs/53162431107) abgenommen (Standardqualität, 960 × 540). FPS-07A/B: PR #9/#12 gemerged, Standard-/High-Aufnahmen visuell geprüft. FPS-02B/03A und 07C: #13–#15 gemerged, sichtbare High-Aufnahme und Treffer/Missionsabschluss geprüft. FPS-06A: vorhandener Despawn-/deathModel-Pfad; CI und visuelle Abnahme offen. Upstream geprüft: Engine main 267dbe8 (Horden/Wegfelder/Startcache), Graphics 7dfe69e und Core c4995a6; beibehalten wird für diesen Schritt Engine 2310bfb bis zum getesteten Pin-Update. Weitere Schritte offen bis PR-Abnahme. Kein Multiplayer und keine vollständige kommerzielle Veröffentlichung im ersten Zielumfang.

FPS-06A: #16 gemerged; FPS-02C: #18 gemerged; Primäraktion, #307-Pin, vollständige Spiel-CI und Sichtprüfung bestanden. #311 ist gemerged, Übernahme der neueren Grafik-Pins erfolgt separat.

FPS-09B: Wächterfreigabe in Mission 01 über vorhandene Engine-Regeln; #18 ist Voraussetzung, unveränderter Engine-Pin. #21 gemerged; vollständige Spiel-CI und Sichtabnahme bestanden. Keine längere Vertical Slice oder Spieler-Schadenssimulation behauptet.

FPS-03B: eigenes nicht-interaktives Fadenkreuz per Engine-HudReticle und getrennt geprüfter Pinwechsel ([ADR-005](adr/005-engine-pin-reticle.md)); Spiel-CI und Sichtabnahme in #25 bestanden, gemerged. Sichtbare Ego-Ausrüstung folgt in FPS-03C, Animation separat.

FPS-05A: ortsgebundenes Alarmfeld und echter Schutzanzug-Verlust mit denselben Engine-Spielregeln; visuelle/CI-Abnahme in #27 bestanden, gemerged. Direkte NPC-Angriffe, erneuter Lauf im Player und längerer Missionsfluss bleiben separat.

FPS-09C: Bergungsroute mit zwei neuen Stationen, persistentem 0–5-Fortschritt und entfernter Schleuse (Raumgraph und Spielregeln im selben Test). PR #29 gemerged; vollständige Spiel-CI und Sichtabnahme bestanden. Weitere Begegnungen und 15–30 Minuten Laufzeit noch nicht erreicht.

FPS-03C.1: separat geprüfter Engine-Pin für vorhandenes optionales `HudViewModel` ([ADR-006](adr/006-engine-pin-view-model.md)); PR #31 gemerged; vollständige Spiel-CI und visuelle Regression bestanden (alle zehn Aufnahmen pixelidentisch zu #29). Eigene sichtbare Ausrüstung und Handschuhe folgen in #24.

FPS-03C: eigenes KAL-6-Modell mit zwei Handschuhen über `HudViewModel`, keine Änderung an Spielphysik oder Trefferpfad; CPU-Geometrietest und Standard/High-Player-Vergleich mit/ohne HUD. PR #32 gemerged; vollständige CI und Sichtabnahme bestanden. Bewegte Posen folgen in FPS-04.

FPS-04A: 12 diskrete KAL-6-Modellposen (bereit, vier Impuls-/Rückkehrphasen, sechs Ladephasen, leer), direkte Auswahl aus den vorhandenen 60-Hz-Spielzuständen. Keine Skelettanimation oder Änderung des Treffer-/Kamerapfads; CPU- und echte Player-Regressionen, PR #34 gemerged; vollständige CI und Sichtabnahme bestanden.

FPS-09D: [Engine-Pin und echter Missionsneustart](adr/007-engine-pin-fresh-run.md). Signalbergung als regulärer Einstieg, R nach Erfolg oder Niederlage nutzt den bestehenden Host-Neustart (während der Mission weiterhin Laden). Frische CPU-Zustände und echte Vergleichsaufnahmen nach beiden Ausgängen; PR #36 gemergt; vollständige Spiel-CI und Sichtabnahme bestanden. Speicherstand, Tutorial und 15–30-Minuten-Spieldauer bleiben offen.

FPS-09E: [F5/F9-Speicherstand](concepts/native-save.md) für Geräteenergie, Fix-Tick-Timer und bestätigten stationären Wächterzustand. Die Engine besitzt weiterhin Regelvariablen, Spielerposition und Speicherdatei. CI und Sichtabnahme ausstehend; levelübergreifende Begegnungen, Tutorial und längere Mission bleiben offen.
