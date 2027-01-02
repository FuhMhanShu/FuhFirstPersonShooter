# Arbeitsweise

Vorbild: FuhTowerDefense. Pro Aufgabe ein Issue mit Abnahme, ein Branch, ein PR. Engine-Lücken im passenden Repository bearbeiten, dort dokumentieren und testen. Engine-Pin erst nach erfolgreichem Upstream-Merge aktualisieren. Vor jedem Meilenstein: die aktuellen drei Upstream-Repositories gegen den Engine-Pin und dessen Grafik-Pins vergleichen, relevante Änderungen samt Kompatibilität bewerten und die Entscheidung dokumentieren. Neue APIs wiederverwenden statt doppelt entwickeln.

## Definition of Done

- [ ] Akzeptanzkriterien erfüllt, verständlicher Code, Unit-Tests und Integrationstests
- [ ] CI vollständig grün; Logs prüfen, niemals fehlgeschlagene Checks übergehen
- [ ] README-Stand, Roadmap und technische Doku im selben PR aktualisiert
- [ ] Lokalisierbare Texte in Daten ablegen, DE/EN bei neuen UI-Funktionen
- [ ] Sichtbare Änderungen: reproduzierbare Player-Screenshots und Sichtprüfung
- [ ] Größere Entscheidungen als ADR dokumentieren
- [ ] Herkunft und Schutzrechte nach [AGENTS.md](../AGENTS.md) geprüft oder begründet nicht prüfpflichtig; keine ungeklärte Auslieferung

CI-Artefakte sind Entwicklungsnachweise, keine kommerziellen Release-Pakete. Im Chat nach jeder wesentlichen Abnahme Status, PR-Link und vorhandene echte Screenshots berichten.

### Sichtprüfung bei ausgefallenem lokalen Executor

Der optionale Workflow `Review existing Player screenshots` liest ausschließlich bereits erfolgreich erzeugte Artefakte desselben Repositories. Er verifiziert Run-ID, exakten Head und Archivgrenzen und überträgt ausgewählte Bilddateien als JPEG-Vorschau in Originalabmessungen, in begrenzten Base64-Logzeilen mit Original-/Vorschau-SHA256. Die PNG-/PPM-Originale bleiben im Artefakt unverändert; die Sichtprüfung erfolgt durch tatsächliches Betrachten, niemals automatisch aufgrund eines erfolgreichen Transfers. Keine Schreibrechte, keine externen Dienste, kein erneuter Build des zu prüfenden Heads. Bei manueller Ausführung wird eine JSON-Liste mit `artifact`, `run`, `head` und `images` übergeben. Die Pull-Request-Erstprüfung verwendet die bekannten, erfolgreichen FPS-02C-/09B-Runs als Bootstrap; danach wird manuell mit den gewünschten exakten Daten ausgelöst.
