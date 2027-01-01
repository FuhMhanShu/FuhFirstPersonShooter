# Stationsdesign – erster Baustein (FPS-07A)

Die Forschungsstation erhält eine eigene visuelle Sprache: Graphit und dunkles
Petrol für technische Grundkörper, kühles Cyan für Diagnoseanzeigen und Amber
für Warnmarkierungen. Der erste Baustein ist ein ca. 1,44 m hohes
Diagnoseterminal mit zurückgesetztem Bildschirm, seitlichen Schienen und
eigenem dreispaltigem Anzeigenmotiv. Keine fremden Modelle oder Texturen.

Das Modell wird als `station-terminal` über den nativen Modellkatalog der
Engine registriert. Die Prefab-Komponente `mesh.model` verwendet dieselbe
Geometrie in Editor und Player; die Engine erzeugt die umschließende
Kollision. Vorhandene Dungeon-Sockel platzieren je ein Terminal im Eingang
und in den übrigen Räumen. Abmessungen und Sockelwahl werden im echten
Player geprüft. Der bestehende Seed bleibt erhalten. Die Vorschau verwendet einen expliziten Startpunkt
und ein handplatziertes, zum Start gerichtetes Terminal; die generische
Wohnraum-Möblierung ist deaktiviert. Die automatische Platzierung bleibt
als Regressionstest erhalten.

## Prüfnachweis

- CPU-Test: deterministische Meshdaten, gültige Indizes, endliche Attribute,
  Fußpunkt, Abmessungen und Vertex-Budget.
- Projekt-Test: Manifest, Prefab und Verweise, reproduzierbare Spawn-Regeln.
- CI: unveränderter echter Player-Smoke mit Screenshots. Sichtprüfung vor
  Merge erforderlich; kein Konzeptbild ersetzt eine Framebuffer-Aufnahme.
- Keine neue Grafiktechnik: vorhandene CSG- und Box-Mesh-APIs werden
  unverändert verwendet. Keine neuen Abhängigkeiten oder fremden Assets.
  Die kommerzielle Rechteprüfung der gesamten Version bleibt offen.

## Nächste visuelle Schritte

Eigene Wandpaneele, Türen, technische Lichtakzente, fiktive Ausrüstung in
Ego-Ansicht und ein gezielt inszenierter Missionsbereich. Dieser erste
Baustein ist noch kein fertig gestaltetes Level.
