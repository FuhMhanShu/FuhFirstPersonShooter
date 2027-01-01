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
