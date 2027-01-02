# FPS-03C – KAL-6 in der Ego-Ansicht (02.01.2027)

Das fiktive, kompakte Industriegerät besitzt zwei seitliche Sensoren, ein rückwärtiges Diagnosefeld, cyanfarbene Anzeigen, bernsteinfarbene Sicherheitsflächen, einen Graphitkörper und zwei isolierte Arbeitshandschuhe mit einzelnen Fingerplatten. Eigenes Design; keine Vorlage eines existierenden Geräts oder Spiels. Die erste starre Pose wird unabhängig von der eigentlichen Impulslogik gehalten.

## Umsetzung

`src/device_model.hpp` verwendet dieselben CPU-Boxmeshes, starren Transformationen und Indexverkettungen wie die vorhandenen Stationsmodelle. Ein deterministischer Modellframe mit 1128 Vertices und 564 Dreiecken; kein Collider, Weltobjekt, eigenes Shaderprogramm oder Änderung von Schadens-/Kamera-/Eingabelogik. Das native Modul registriert das Modell einmal über den bekannten Modellkatalog und gibt einen `HudViewModel` mit begrenzter Fläche rechts unten zurück. Die Engine verwendet ihre vorhandene FigureView mit eigener Beleuchtung und eigener tiefengeprüfter Fläche, nicht die tatsächliche Weltbeleuchtung. Das Fadenkreuz bleibt frei; bei Dialog, Menü, Endbanner, ohne HUD oder nicht unterstützter GL-Version blendet der Host die Darstellung aus (kein Ersatzbild). Das Modell ist eine Spielansicht, keine realistische Kamera-/Knochenanimation. Die Fingerplatten und Manschetten sind stilisierte Bauteile, keine anatomische Simulation.

Die Darstellung verändert keine Spielregeln oder Tastatur-/Maussteuerung und benötigt keine neuen Texte. FPS-04 behandelt erkennbare Impuls-/Ladeposen separat.

## Abnahme und Nachweis

- `device_model_test`: deterministischer Meshaufbau, gültige Indizes, endliche Attribute, Normalen, Modellgrenzen, Materialfarben, beide Handschuhe, maximal 1000 Dreiecke und dekorativer Modelltyp.
- Standard 960 × 540 und High 1280 × 720: vorhandene echte Player-Aufnahmen und identische Aufnahmewege ohne HUD; Pixelvergleich in der unteren rechten Bildregion registriert vorhandene warme und cyanfarbene geometrische Merkmale. Die Stationsprüfung schließt das vollständige Ego-Viewport aus. Die bisherige zentrale Reticle-, Wächter-, Sieg-/Verlust-, CPU- und Audioprüfung läuft unverändert. Sichtprüfung benötigt tatsächlich heruntergeladene PNGs.
- Lokal: gezielter C++17-CPU-Geometrietest mit Warnungen als Fehler erfolgreich; tatsächliche `boxData`-Implementierung und Header mit den gepinnten Core-Blob-SHAs abgeglichen. Modul-Syntaxprüfung mit verfügbaren, gezielt vom Engine-Pin ergänzten Headern erfolgreich. Originale #29-Bilder erfüllen weiterhin die verschärfte Stationsprüfung. Vollständiger Build/Spieltest in CI (lokaler Git-Fetch ist wegen Zertifikatskette nicht verfügbar; Executor trennte sich nach den gezielten Prüfungen).

Upstream am 02.01.2027 verglichen: Engine main `8a9e5eec8aa7ca2d800accd0066113be776d13f5` (10 Commits seit Spielpin `13c1b44574579a39881955c5d171e7dd0135bc2f`, der alle nötigen APIs enthält), Graphics main `91f5a927975108e0176ddce07457aee82fb723bf` (6 Commits seit Pin `3582e34931be942a9a5654fa630e921840695650`), Core main `a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7` (identisch). Kein weiterer Pinwechsel. Eigene Modellinhalte, vorhandene Routine-APIs; keine neue technische Methode oder Fremdassets, daher keine neue Verfahrensprüfung. Keine kommerzielle Rechtefreigabe; siehe [ADR-006](../adr/006-engine-pin-view-model.md).
