# FPS-04A – starre Impuls- und Ladeposen (02.01.2027)

Eigene KAL-6-Egoausrüstung aus FPS-03C (#32). Das bereits vorhandene Engine-HUD akzeptiert einen Modellframe und eine Drehung um die Hochachse. Dieser Schritt gestaltet ausschließlich Spielinhalte: vier kurze Impuls-/Rückkehrposen, sechs Ladeposen, eine leere und die unveränderte Bereitschaftspose. Keine neue Animationsmethode, keine Knochen, Interpolation, Kameraeffekte, Eingabe- oder Trefferänderungen. Beide Handschuhe folgen dem Instrument starr; kein Wechselmagazin oder realer Waffenvorgang.

## Takt und Zuständigkeit

`src/device_pose.hpp` leitet den Frame unmittelbar aus dem bestehenden `PulseDevice` ab. Die Tabelle enthält von Hand gesetzte Roll-, Höhen- und Blickwinkelwerte. `src/device_model.hpp` verwendet dieselbe vorhandene starre Z-Rotation wie die ursprünglichen Manschetten; Positionen und Normalen werden zum Erzeugen des kleinen Framekatalogs analog transformiert. Farben, UVs und Indizes bleiben unverändert. `HudViewModel.frame` und `turn` wählen den Inhalt, die restliche Engine-Viewport-Konfiguration bleibt unverändert. Der native Readout protokolliert Frame und Restticks.

| Zustand | Frame | Ticks (60 Hz) |
| --- | --- | --- |
| bereit | 0 | unverändert |
| Impuls/Rückkehr | 1–4 | je 3, 12 insgesamt |
| Aufladen | 5–10 | je 9, 54 insgesamt |
| leer | 11 | bis akzeptiertem Laden |

Nur akzeptierte Aktionen verändern den tatsächlichen Gerätezustand. Abgewiesene/mehrfach gedrückte Befehle, Pausen und große Tickfortschritte erzeugen keine abweichende visuelle Zeitleiste. Ein neues ECS-Gerät beginnt bereit. Die Darstellung bleibt nicht-interaktiv und wird weiterhin vom Host bei Dialog/Endbanner oder ohne HUD ausgeblendet. Aktuell bewusst diskrete Posen; optische Verfeinerung und weitere Figurenanimationen separat.

## Abnahme

- `device_pose_test` ohne Engine: jeder einzelne Erholungs-/Ladetick, blockierte Eingaben, voller/leerer Zustand, Zeitgrenzen, Reset.
- `device_model_test`: 12 deterministische CPU-Modellframes mit identischen Indizes, Farben und UVs; gültige endliche Attribute, Normalen, Grenzen, unverändertes Viewport und Bereitschaftspose.
- Echte Standard-Player-Aufnahmen von Impuls, Ladung und Rückkehr mit geprüften Zustands-/Frame-Markern (Restticks 9, 31, 0), Vergleich gegen bereit/ohne HUD, Bildregion und Fadenkreuz. Bestehende Standard/High-, Mission-, Treffer-, Ausblendungs- und Audio-CI unverändert. Tatsächliche Sichtabnahme vor Merge; kein simuliertes Vorschaubild.
- Lokaler Executor beim Erstellen offline; vollständiger Build, CPU- und Bildtests in CI. Kein lokaler erfolgreicher Build behauptet.

## Upstream und Rechte

Engine main `100905f695e0eaa092be618634257ac0607ba911` (15 Commits vor Pin `13c1b44574579a39881955c5d171e7dd0135bc2f`): parallele Player-, Effekt- und Neustartänderungen, für diese Pose nicht erforderlich. Graphics main `b03e75befa2e1e632bc6a2bd7ec9b6139d28a7c2` (9 Commits vor Pin `3582e34931be942a9a5654fa630e921840695650`): u. a. GPU-Skinning-Arbeiten, hier nicht benötigt; Core main und Pin `a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7` identisch. Der bestehende FigureView-Player wählt bereits explizit den angeforderten Modellframe. Keine Pinänderung oder neue Abhängigkeit. Routine-Inhaltsauthoring mit unveränderten API-/Transformationsverfahren, kein neuer technischer Ansatz; keine neue Verfahrensprüfung erforderlich. Keine externe Vorlage, keine fremden Assets; keine kommerzielle Rechtefreigabe. Siehe [ADR-006](../adr/006-engine-pin-view-model.md).
