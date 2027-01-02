# FuhFirstPersonShooter

Eigenständiges 3D-Spiel auf FuhGameEngine. Arbeitstitel **NACHTSIGNAL**: Eine verlassene Forschungsstation sendet ein letztes Signal. Erkundung, Spannung und stilisierte Sci-Fi-Kämpfe gegen fiktive Gegner.

**Stand heute:** FPS-00 – Entwicklungsgerüst und begehbarer moderner Test-Dungeon in Ego-Perspektive, [Linux-CI erfolgreich](https://github.com/FuhMhanShu/FuhFirstPersonShooter/actions/runs/53162431107). Fiktives [Impulsgerät](docs/concepts/pulse-device.md) mit Energiekreislauf, nativem HUD und [eigenen Klangeffekten](docs/concepts/device-audio.md) (FPS-02A); Treffer und Abschaltung des Wächters im separaten Testlevel. Erste [Stationsausstattung](docs/concepts/station-design.md) mit eigenen 3D-Bauteilen, Portalrahmen und farbiger Engine-Beleuchtung (FPS-07A/B/C); keine vollständige Grafik- oder Leistungsabnahme. [Mission 01: Signalbergung](docs/concepts/signal-recovery.md) als spielbarer Integrationsabschnitt mit Wächter-Blockade, zwei Kalibrier-/Prüfstationen und einer Extraktion auf einem Weg durch acht der neun verbundenen Räume. Die Signalbergung ist das reguläre Startlevel; R startet nach Sieg oder Niederlage eine frische Mission (FPS-09D). [F5/F9-Speichern und Laden](docs/concepts/native-save.md) für den laufenden Missionsabschnitt (FPS-09E, Abnahme ausstehend). Fiktives Wächter-Alarmfeld mit Schutzanzug-Schaden und Verlustzustand in Mission 01. Eigener [Stationswächter](docs/concepts/station-sentry.md) im getrennten Testlevel, mit [Trefferintegration und visueller Abschaltung](docs/concepts/sentry-combat.md) im Testlevel. Primäraktion per Linksklick bei eingefangener Maus, F als Ersatz, R zum Laden während der laufenden Mission ([FPS-02C](docs/adr/004-engine-pin-primary.md)). Eigenes [KAL-6-Fadenkreuz](docs/concepts/device-reticle.md) (FPS-03B). [Eigene KAL-6-Ego-Ausrüstung mit Handschuhen](docs/concepts/device-view-model.md) (FPS-03C), dargestellt über das optionale 3D-HUD der Engine; [starre Impuls- und Ladeposen](docs/concepts/device-poses.md) aus den vorhandenen Spielticks (FPS-04A).

- [Vision und Roadmap](docs/roadmap.md)
- [Entwickler-Doku](docs/entwickler.md)
- [Arbeitsweise](docs/arbeitsweise.md)
- [Rechte und Quellen](CREDITS.md)
- [Lizenz](LICENSE) – proprietär, keine Nutzung ohne ausdrückliche Zustimmung des Rechteinhabers.

```sh
bash tools/build.sh -DFUHGL_LINUX_BACKEND=EGL
./build/fuh_first_person_shooter .
# Getrennte Entwicklungsprüfstände:
./build/fuh_first_person_shooter . --level station
./build/fuh_first_person_shooter . --level sentry-lab
```

Powered by [FuhGameEngine](https://github.com/FuhMhanShu/FuhGameEngine) · [FuhGlGraphics](https://github.com/FuhMhanShu/FuhGlGraphics) by FuhMhanShu
