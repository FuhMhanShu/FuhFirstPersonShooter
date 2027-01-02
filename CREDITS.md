# Herkunft und Lizenzen

- Eigene Spielinhalte und Spielcode: FuhMhanShu, [LICENSE](LICENSE).
- FuhGameEngine: [7969520](https://github.com/FuhMhanShu/FuhGameEngine/commit/7969520d3776308eb6061986e6a69cf9208c4154), siehe deren LICENSE, LICENSING.md und THIRD_PARTY.md. Von ihr gepinnte FuhGlGraphics-Revision: 7dfe69e4031e9634358bc7e568c9505d6d7f49e4, FuhGLCore-Revision: c4995a67a71943d752fe73306994aaed6a815139. Engine und Grafikbibliotheken verwenden laut deren Dokumentation PolyForm Noncommercial 1.0.0.
- FPS-00: Levelparameter selbst erstellt, keine externen Spielassets. Schon vorhandene, separat lizenzierte Engine-Generatoren und deren Abhängigkeiten werden unverändert für Entwicklungs-CI verwendet.
- FPS-02A.2: vier eigenständige Soundeffekt-Rezepte aus konkreten Synthese-Parametern; vorhandene Engine-Audio-API und Synthese unverändert. Keine Samples, Sprachaufnahmen oder Musik.
- FPS-07A: eigenes Terminal- und Paneel-Design, Geometrie aus unveränderten CSG-/Box-APIs der gepinnten Bibliothek, keine fremden Spielassets oder neuen Abhängigkeiten.
- Keine kommerzielle Freigabe. Vollständiges Inventar einschließlich aller transitiven Bibliotheken, Lizenztexte und offenen Schutzrechtsprüfungen vor einem Release abgleichen.

- FPS-03A/FPS-02B: eigener mechanischer Stationswächter, vorhandene Boxmeshes und öffentlich dokumentierte Engine-Moduleingaben; keine neuen Drittanbieter-Assets.
- FPS-06A: eigene starre Posen des vorhandenen Stationswächters, keine neuen Modelle aus externer Quelle, keine neue Animationsmethode oder Abhängigkeit.

- FPS-02C: vorhandene opt-in Primäraktion, unveränderte Grafik-/Core-/Bullet-Pins. Routineintegration der Spielbefehle, keine neue technische Methode, keine Fremdassets oder zusätzlichen Abhängigkeiten.

- FPS-09B: eigene Missionsdaten und Spielzustandsintegration über vorhandene Engine-Regeln/VariableRequest; keine neue technische Methode, keine Fremdassets, keine zusätzlichen Abhängigkeiten oder Pin-Änderung. Vor kommerzieller Auslieferung bleiben die dokumentierten Rechteprüfungen erforderlich.
