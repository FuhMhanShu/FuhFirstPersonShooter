# Stationswächter – FPS-03A

Ein eigener mechanischer Wächter mit zwei Kettenpods, dunklem Panzergehäuse,
Metallstreben und orangefarbener Sensorleiste. Das native Modell
`station-sentry` besteht ausschließlich aus vorhandenen Engine-Boxmeshes
und eigenen Farben; die Kollision bzw. Trefferhülle des NPC hat Radius
0,58 m und Höhe 1,82 m. Keine fremden Modelle, Texturen oder neue Technik.

Der Testraum `sentry-lab` und die Mission `signal-recovery` nutzen den bekannten Dungeon-Seed
173. Einmal pro frischer Registry erzeugt das native Modul einen
`runtime::SpawnRequest` für drei Lebenspunkte und vorhandenes
`npc.agent`-Verhalten `guard` (dreht sich zum Spieler, läuft nicht).
Der Host besitzt und aktualisiert den NPC. In der Mission sperrt der Wächter das Signalterminal bis zur bestätigten Deaktivierung; das Start-Testlevel bleibt frei.
Der Wächter ist noch kein vollständiger Gegner: Treffer und Abschaltung
sind integriert ([FPS-02B/06A](sentry-combat.md)), Angriff und
Schadenssystem für den Spieler fehlen.

```sh
./build/fuh_first_person_shooter . --level sentry-lab
```

Der CPU-Test `station_sentry` prüft deterministische gültige Geometrie,
Maße, einmaligen Spawn und Leveltrennung. CI prüft im echten Player
genau einen vorhandenen NPC, keine Wand-/Wassertritte und sichtbare
orangefarbene Pixel im zentralen Frame. Die Bildprüfung ist nur ein
grober Regressionstest; tatsächliche optische Abnahme separat.
