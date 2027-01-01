# Energieimpuls gegen den Stationswächter – FPS-02B

Nur im getrennten NPC-Testlevel registriert das Spiel eine `EyeAim`-Abfrage
der Engine. Der Player liefert pro festem Tick ein frisches Blickergebnis.
Der KAL-6-Energieimpuls benötigt weiterhin genau eine Zelle und die bisherige
Erholung. Ausschließlich ein akzeptierter Impuls kann den nächstgelegenen,
von der Engine sichtbaren, bekannten Roboter treffen. Verdeckte oder
ungültige Treffer, fremde IDs, Laden und Wiederholung in der Erholungszeit
erzeugen keinen Strike.

Die rein fiktiven Werte sind drei Energiepunkte für den Wächter, ein Punkt
pro Impuls und zwölf Meter Reichweite im Testlevel. Der Host besitzt den
Akteur und ändert seine Lebenspunkte. Das Modul erhält `Hurt` und
`Defeated` und zählt bestätigte Deaktivierung; es schätzt sie nicht aus
Schusszählung. Der Befehl bleibt vorübergehend F, Linksklick folgt nach
Engine-Integration. Kein Gegnerangriff oder Spieler-Schaden, keine
neue Grafik- oder Physikmethode.

`sentry_combat` prüft die akzeptierten und abgelehnten Fälle,
ECS-Anforderung, keine doppelten Impulse, bestätigten Zustand und
Fremdereignisse. Der reale Player-Script-Smoke deaktiviert genau einen
Wächter mit drei Impulsen und schreibt eine zweite Screenshot-Datei.
