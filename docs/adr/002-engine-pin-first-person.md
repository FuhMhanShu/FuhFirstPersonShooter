# ADR-002 – Engine-Pin für Ego-Steuerung

Status: Versionswechsel zur CI- und visuellen Abnahme.

## Entscheidung

FuhGameEngine von `43f035ed811c270a33f63f419034a5da01d92bd0` auf
`a917668a04d56bed834799daa482a73f15e35d67` aktualisieren (23 Commits
vorheriger Stand ist direkter Vorfahr). Damit übernimmt NACHTSIGNAL
die bereits gemergten Engine-Funktionen:

- [#298](https://github.com/FuhMhanShu/FuhGameEngine/pull/298): Augen-Pitch bis ±85 Grad.
- [#300](https://github.com/FuhMhanShu/FuhGameEngine/pull/300): relativer Mausfang im Spielerfenster; erster Klick fängt die Maus, Freigabe bei Fokus-/Moduswechsel.
- [#302](https://github.com/FuhMhanShu/FuhGameEngine/pull/302): Sprint im Augenmodus mit Shift, bestehender Kollisionssolver.

Die gepinnte FuhGlGraphics-Version bleibt `7dfe69e4031e9634358bc7e568c9505d6d7f49e4`.
FuhGLCore wechselt auf `c4995a67a71943d752fe73306994aaed6a815139`
([#87](https://github.com/FuhMhanShu/FuhGLCore/pull/87), 3 Commits für Mausfang).
Alle drei Hauptzweige und die Dateilisten der Änderungen überprüft.
In den verglichenen Dateilisten keine Änderung an Lizenzdateien oder
neuen Drittanbieter-Abhängigkeiten; [Credits](../../CREDITS.md) aktualisiert.

## Abnahme

Upstream-Paket-CI für die jeweiligen gemergten Funktionen war grün.
Das Spiel muss mit dem neuen Pin neu gebaut werden; Daten-, Geräte-,
Audio- und Stationsmodelltests sowie Player-Smoke in standard/high,
inklusive visueller Regression. Keine neue Rendering-/Physikmethode
im Spiel. Native Eingabe auf physischer Hardware bleibt separat offen.
Ducken und Blickabfrage noch nicht übernommen; die nächste Pin-Änderung
folgt erst nach ihrer jeweiligen Freigabe. Kein kommerzielles Release.
