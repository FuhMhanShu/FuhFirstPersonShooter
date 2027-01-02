# Energieimpuls gegen den Stationswächter – FPS-02B

Im getrennten NPC-Testlevel und in Mission 01 registriert das Spiel eine `EyeAim`-Abfrage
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
Schusszählung. Linksklick bei eingefangener Maus und alternativ F nutzen über FPS-02C dieselbe Gerätezustandsmaschine. Kein Gegnerangriff oder Spieler-Schaden, keine
neue Grafik- oder Physikmethode.

`sentry_combat` prüft die akzeptierten und abgelehnten Fälle,
ECS-Anforderung, keine doppelten Impulse, bestätigten Zustand und
Fremdereignisse. Der reale Player-Script-Smoke deaktiviert genau einen
Wächter mit drei Impulsen und schreibt eine zweite Screenshot-Datei.

## FPS-06A: sichtbare Abschaltung

Nur die erste bestätigte `Defeated`-Meldung erzeugt einen `DespawnRequest`.
Der Host entfernt den Akteur und spielt das vorhandene `deathModel`-Modell
`station-sentry-shutdown` einmal ab. Zehn eigene, starre Mesh-Posen lassen
Sensoren erlöschen und das Gehäuse nach hinten auf den Boden kippen.
Die bestehende Frame-Animation der Engine bleibt unverändert. Das HUD
meldet die Abschaltung; weitere Ereignisse erzeugen keine zweite Entfernung.

CPU-Tests prüfen gleiche Topologie, endliche Normalen, Bodenhöhe,
keine leuchtenden Sensoren und genau einen Despawn trotz wiederholter
Bestätigung. CI wartet auf die letzte Pose, prüft 0 aktive NPCs und den
Unterschied der tatsächlichen Sensorpixel im Vorher/Nachher-Bild.
FPS-09B verbindet den bestätigten Abschaltzustand mit der Missionsvariable `relay-unlocked`. Nur in Mission 01 wird einmalig die vorhandene `VariableRequest`-Schnittstelle ausgelöst. Die visuelle Abnahme erfolgt separat. Noch kein Gegnerangriff oder Spielerschaden.
