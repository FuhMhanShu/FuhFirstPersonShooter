# Herkunft und Lizenzen

- Eigene Spielinhalte und Spielcode: FuhMhanShu, [LICENSE](LICENSE).
- FuhGameEngine: [7081ab4](https://github.com/FuhMhanShu/FuhGameEngine/commit/7081ab4134a3ad0b6bb3b5dbb0dbae43e2e52a57), siehe deren LICENSE, LICENSING.md und THIRD_PARTY.md. Von ihr gepinnte FuhGlGraphics-Revision: 3582e34931be942a9a5654fa630e921840695650, FuhGLCore-Revision: a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7. Engine und Grafikbibliotheken verwenden laut deren Dokumentation PolyForm Noncommercial 1.0.0.
- FPS-00: Levelparameter selbst erstellt, keine externen Spielassets. Schon vorhandene, separat lizenzierte Engine-Generatoren und deren Abhängigkeiten werden unverändert für Entwicklungs-CI verwendet.
- FPS-02A.2: vier eigenständige Soundeffekt-Rezepte aus konkreten Synthese-Parametern; vorhandene Engine-Audio-API und Synthese unverändert. Keine Samples, Sprachaufnahmen oder Musik.
- FPS-07A: eigenes Terminal- und Paneel-Design, Geometrie aus unveränderten CSG-/Box-APIs der gepinnten Bibliothek, keine fremden Spielassets oder neuen Abhängigkeiten.
- Keine kommerzielle Freigabe. Vollständiges Inventar einschließlich aller transitiven Bibliotheken, Lizenztexte und offenen Schutzrechtsprüfungen vor einem Release abgleichen.

- FPS-03A/FPS-02B: eigener mechanischer Stationswächter, vorhandene Boxmeshes und öffentlich dokumentierte Engine-Moduleingaben; keine neuen Drittanbieter-Assets.
- FPS-06A: eigene starre Posen des vorhandenen Stationswächters, keine neuen Modelle aus externer Quelle, keine neue Animationsmethode oder Abhängigkeit.

- FPS-02C: vorhandene opt-in Primäraktion, unveränderte Grafik-/Core-/Bullet-Pins. Routineintegration der Spielbefehle, keine neue technische Methode, keine Fremdassets oder zusätzlichen Abhängigkeiten.

- FPS-09B: eigene Missionsdaten und Spielzustandsintegration über vorhandene Engine-Regeln/VariableRequest; keine neue technische Methode, keine Fremdassets, keine zusätzlichen Abhängigkeiten oder Pin-Änderung. Vor kommerzieller Auslieferung bleiben die dokumentierten Rechteprüfungen erforderlich.

- FPS-03B: eigenes transparentes KAL-6 HUD-Bild, bestehender HudPainter und HudReticle. Keine fremden Assets, kein zusätzliches Verfahren und keine neue Bibliothek; Versionswechsel siehe [ADR-005](docs/adr/005-engine-pin-reticle.md).

- FPS-05A: eigene Level-Regeln, DE/EN-Texte und selbst gezeichnetes Schutzanzug-Symbol; unveränderte GameLogic/HudPainter/HudStock-APIs und Pins, keine neue technische Methode oder Fremdinhalte.

- FPS-09C: eigener Missionsfluss, Level-Platzierungen, Farblicht-Plan, HUD-Symbol und DE/EN-Texte; verwendet unverändert bestehende Engine-Trigger-, Lampen-, GameLogic- und Dungeon-APIs sowie die eigenen Stationsterminals. Kein neues technisches Verfahren, keine Fremdassets und kein Pinwechsel.

- FPS-03C.1: [ADR-006](docs/adr/006-engine-pin-view-model.md), vorhandene optionale FigureView-Schnittstelle; Grafik-/Core-/Bullet-Pins sowie Engine-Lizenz-/Inventarblobs unverändert. Keine neuen Spielassets oder aktivierten Renderingverfahren.

- FPS-03C: eigenes industrielles KAL-6-Instrument und zwei modellierte Schutzhandschuhe. Geometrie aus der vorhandenen `shapes::boxData`-API und denselben CPU-Mesh-/Materialregeln wie Stationsmodelle; die vorhandene FigureView-/HudViewModel-Schnittstelle rendert das Modell. Keine fremden Assets, kein neuer Renderer, keine neue technische Methode und keine Änderung der Pins.

- FPS-04A: eigene starre KAL-6-Posen aus dem vorhandenen Modell #32, unveränderte Standard-Rotation und FigureView-Frameauswahl des Pins. Keine fremden Assets, Bibliotheken, Pins oder neuen technischen Verfahren; [Nachweis](docs/concepts/device-poses.md). Keine kommerzielle Freigabe.

- FPS-09D: [ADR-007](docs/adr/007-engine-pin-fresh-run.md), geprüfte Engine-Neustartkorrektur, Grafik-/Core-/Bullet-Pins unverändert. Das geänderte Engine-Herkunftsinventar vermerkt zusätzlich einen aktualisierten MakeHuman-Datensatz (CC0-1.0, exakt geprüfte Upstream-Lizenzdatei); NACHTSIGNAL referenziert oder übernimmt dieses Modell nicht. Kein neues Spielasset oder eigenes technisches Verfahren. Ursprüngliches Stations-Testlevel bleibt separat, die eigene Mission ist regulärer Einstieg. Keine kommerzielle Freigabe.
