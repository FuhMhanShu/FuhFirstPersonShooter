# FPS-09E – Speicherstand im laufenden Missionsabschnitt

F5 speichert über die vorhandene Engine-Speicherstandfunktion, F9 lädt in
eine frische Registry. Die Engine besitzt Spielerposition, Schutzanzug,
Missionsvariablen, Zeit, Objekte und die Speicherdatei. Das Spiel ergänzt nur
die eigenen Werte über `project::NativeState` (Schema-Version 1):

- KAL-6: Energie, Restticks der Erholung/Ladung, Anzahl bestätigter Geräteimpulse.
- Stationärer Wächter der aktuellen Begegnung: zuletzt vom Host bestätigte
  Gesundheit, Anzahl Trefferanforderungen, Abschaltzustand.
- Level-ID zur Zuordnung der Begegnung. Keine ECS-Handles, Raycast-Ergebnisse,
  Beleuchtung, Eingabewarteschlangen oder Darstellungsdaten in der Datei.

Die Daten werden vollständig validiert, bevor Komponenten erzeugt werden.
Unbekannte Versionen, fehlende oder falsche Typen und unmögliche Zustände
führen zu einem vom Host gemeldeten Ladefehler statt stiller Heilung.
Beim Speichern zwischen Strike und Host-Feedback oder vor Verbuchung der
Relaisfreigabe wird der Host um einen weiteren Tick gebeten. Der Host
speichert erst nach den Spielregeln. Nach dem Laden wird ein aktiver Wächter
am unveränderten Spawnpunkt mit seiner bestätigten Restgesundheit erzeugt.
Ein abgeschalteter Wächter bleibt abwesend; sein Abschalten und der
Relais-Delta werden nicht noch einmal ausgespielt. Das eigene Gerät wird mit
dem bestehenden Eingabe-Opt-in erzeugt.

**Grenze:** Der aktuelle Wächter ist ortsfest; eine Laufroute,
Animation mitten im Clip oder NPC-Position wird nicht persistiert.
Die derzeitigen Levels haben keine Übergangsroute. Für künftige
Levelwechsel bleibt das Gerät erhalten, eine andere Begegnung beginnt
frisch; die Rückkehr zu bereits besuchten Begegnungen und die Behandlung
eines Übergangs mit ausstehenden NPC-Ereignissen sind ein eigener Schritt.
Ein frischer Lauf bleibt ein frischer Zustand und lädt keinen Speicherstand.

## Abnahme

- CPU: Gerätewiederherstellung in Erholungs-/Ladeticks; Ablehnung
  inkonsistenter Snapshots ohne Änderung; JSON-Roundtrip, verzögerter Save,
  genau ein Spawn mit Restgesundheit, abgeschalteter Wächter ohne Spawn
  oder erneute Regeländerung, ungültige Daten vor ECS-Mutation.
- Player (CI): F5 bei teilbeschädigtem Wächter, verändern, F9 zurück und den rekonstruierten Wächter mit zwei weiteren Treffern
  tatsächlich abschalten; F5 nach Kalibrierung und Abschalten, verändern, F9 zurück; anschließend
  gespeicherte Mission bis zum Erfolg fortsetzen. Echte Player-Aufnahmen
  `save-active.png`, `save-active-defeat.png`, `save-disabled.png`, `save-complete.png` mit Logs im
  bestehenden Artefakt. Isolierte CI-Speicherordner; keine echten Benutzerdaten.

## Upstream und Herkunft

Verglichen vor Implementierung: Engine main
`100905f695e0eaa092be618634257ac0607ba911` (+9 gegenüber Pin
`7081ab4134a3ad0b6bb3b5dbb0dbae43e2e52a57`): Menschen-/Editoränderungen,
keine Änderung an NativeState oder Host-Speicherlogik;
Graphics main `b03e75befa2e1e632bc6a2bd7ec9b6139d28a7c2` (+9 gegenüber
`3582e34931be942a9a5654fa630e921840695650`): GPU-Skinning/Menschen,
JSON-Ausgabeformat und zusätzlicher Base64-Encoder, keine Änderung an den
hier benötigten Typen oder ganzzahligen Werten. Core main und Pin identisch
`a7428f9b7cf1cc8dcf412f45c2d5363f4de193c7`.
Kein Wechsel erforderlich; die bestehende, bereits geprüfte Engine-Version
bleibt unverändert. Routine-Serialisierung mit vorhandenem JSON und
NativeState – kein neues technisches Verfahren, keine neuen
Drittbibliotheken oder Assets, keine zusätzliche Patentprüfung erforderlich.
Keine kommerzielle Freigabe.
