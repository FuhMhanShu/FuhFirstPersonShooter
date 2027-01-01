# ADR-003 – Engine-Pin für Blickabfrage

Engine auf `2310bfbf9f78a27b2da48547ec810ce591aaf1c0` aktualisieren.
Die bereits gemergte [Blickabfrage](https://github.com/FuhMhanShu/FuhGameEngine/pull/306)
hat unter Ubuntu x64/ARM64, macOS und Windows alle Paketprüfungen
[bestanden](https://github.com/FuhMhanShu/FuhGameEngine/actions/runs/53175506395).
Ebenfalls enthalten: [Duck-Kapsel und Freiraumprüfung](https://github.com/FuhMhanShu/FuhGameEngine/pull/304);
Duck-Eingabe und Kamerahöhe folgen noch.

Graphics und Core bleiben unverändert. Das Spiel nutzt ausschließlich
`runtime::EyeAim` und die bestehende `runtime::Strike`-Schnittstelle
im separaten NPC-Testlevel. Keine eigene Strahlverfolgung oder Physik,
keine neuen Bibliotheken. Linksklick folgt nach separat gemergtem
Engine-PR #307. Spiel-CI für den exakten Pin obligatorisch.
