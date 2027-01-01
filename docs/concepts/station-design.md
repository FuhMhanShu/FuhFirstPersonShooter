# Stationsdesign – erster Baustein (FPS-07A)

Die Forschungsstation erhält eine eigene visuelle Sprache: Graphit und dunkles
Petrol für technische Grundkörper, kühles Cyan für Diagnoseanzeigen und Amber
für Warnmarkierungen. Der erste Baustein ist ein ca. 1,44 m hohes
Diagnoseterminal mit zurückgesetztem Bildschirm, seitlichen Schienen und
eigenem dreispaltigem Anzeigenmotiv. Keine fremden Modelle oder Texturen.

Das Modell wird als `station-terminal` über den nativen Modellkatalog der
Engine registriert. Die Prefab-Komponente `mesh.model` verwendet dieselbe
Geometrie in Editor und Player; die Engine erzeugt die umschließende
Kollision. Ein handplatziertes Terminal und zwei eigens modellierte Wandpaneele
(`station-bulkhead`, 1,86 × 3,0 m) flankieren das erste Portal. Die
automatische Sockelplatzierung bleibt für die übrige Levelgenerierung
erhalten. Keine generischen Wohnzimmermöbel.

Der CPU-Generator für Seed 173 liefert Eingang (4,5 / 4,5), Innenhalbbereich
3,1 m und erstes Portal in +Z bei (4,5 / 9). Der Player verwendet seinen
normalen Eingangsblick; die CI läuft über `walk:preview-anchor` rückwärts
zum reproduzierbaren Bildstand, ohne die Kamera umzudrehen. Die Paneele
enden vor der freien Portalbreite; die mittlere Laufspur bleibt frei.

## Prüfnachweis

- CPU-Test: deterministische Meshdaten, gültige Indizes, endliche Attribute,
  Fußpunkt, Abmessungen und Vertex-Budget.
- Projekt-Test: Manifest, Prefab und Verweise, reproduzierbare Spawn-Regeln.
- CI: echter Player-Smoke mit Screenshots und Mindestzahl cyanfarbener
  Szenenpixel außerhalb des HUD (keine Wand-only-Aufnahme). Sichtprüfung vor
  Merge erforderlich; kein Konzeptbild ersetzt eine Framebuffer-Aufnahme.
- Keine neue Grafiktechnik: vorhandene CSG- und Box-Mesh-APIs werden
  unverändert verwendet. Keine neuen Abhängigkeiten oder fremden Assets.
  Die kommerzielle Rechteprüfung der gesamten Version bleibt offen.

## Nächste visuelle Schritte

Weitere Paneele, Türen, fiktive Ausrüstung in
Ego-Ansicht und ein gezielt inszenierter Missionsbereich. Dieser erste
Baustein ist noch kein fertig gestaltetes Level.

## FPS-07B – Lichtregie

Drei nicht flackernde native `runtime::Lamp`-Punktlichter an unsichtbaren
Markern beleuchten den Eingang: Cyan (Diagnose), Amber (Warnseite) und ein
kühles, neutraleres Fülllicht. Das vorhandene Dungeon-`gloom` reduziert
das Grundlicht auf 58 % Abdunklung. Das native System erzeugt die Lampen
einmal pro Stationsregistry; andere Levels erhalten diese Lichter nicht.
Keine neue Rendererfunktion. Intensitäten sind erste Erfahrungswerte und
müssen anhand der tatsächlichen Standard-/High-Aufnahmen visuell abgestimmt
werden. Der ECS-Test prüft Werte, Fremdlevel und Idempotenz, der Datentest
die Marker. Der CI-Smoke erzeugt beide echten Framebuffer-Aufnahmen.

## FPS-07C – Räume und Portalrahmen

Vorhandene Paneele werden in Signalbergung und Wächterlabor handplatziert.
Ein eigener 2,24 × 0,36 m breiter Portalaufsatz aus denselben Boxmeshes
bringt Rippen, Statusanzeigen und einen zusammenhängenden technischen
Rahmen. Seine Unterkante sitzt mindestens 2,4 m über dem Fußboden;
die bisher geprüfte zentrale Laufspur bleibt erhalten. Der Missions-Smoke
und drei echte Impulstreffer kontrollieren die freie Durchquerung bzw.
Blickachse erneut. Das Labor erhält drei, die Mission fünf eigene
vorhersehbare Punktlichter (Farb- und Schlüssellicht, Warnseite,
Extraktionsbereich). Die Portalrahmen-CPU-Meshdaten und alle drei
Lichtpläne werden getestet. CI erstellt zusätzlich eine echte
High-Aufnahme des Wächters. Keine neue Renderingmethode oder Fremdassets;
die Farbwirkung und der Durchgang werden visuell geprüft.
