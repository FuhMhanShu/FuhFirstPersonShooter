# NACHTSIGNAL – Mission 01: Signalbergung (FPS-09A)

Die erste Mission ist ein kleiner, spielbarer Integrationsabschnitt und
kein vollständiger Vertical Slice. Eine verlassene Station sendet ein
instabiles Diagnosesignal. Der Spieler muss in der richtigen Reihenfolge
drei nahbereichsbasierte Stationen passieren.

1. Energieversorgung am ersten KAL-Terminal aktivieren: Raum 0, Power-Zone.
2. Im benachbarten Labor das Signal erfassen: Raum 1, Signal-Zone.
3. Zur Eingangsschleuse zurückkehren: Extraktionszone.

Mit Schritt 1 startet ein 120-Sekunden-Zeitfenster. Zu frühes Betreten
einer späteren Zone verändert die Mission nicht; wiederholtes Betreten
startet den Timer nie neu. Schritt 3 beendet die Mission erfolgreich.
Bei Ablauf geht das Signal verloren. Die vorhandene Engine-Regelanzeige
meldet Ziele und Abschluss in Deutsch oder Englisch.

Implementierung: `levels/signal-recovery.json` verwendet die bereits
geprüften Engine-Spiellogik-Regeln, Trigger-Prefabs und den bekannten
Dungeon-Seed 173 (Eingang 4,5 / 4,5, benachbarter Raum 4,5 / 13,5,
Portal +Z). Eigene Daten und Texte, keine neue Technik, keine fremden
Spielassets. Das technische Startlevel bleibt vorerst unverändert.

## Reproduzieren

```sh
./build/fuh_first_person_shooter . --level signal-recovery
```

Der CPU-Test `signal_recovery_mission` lädt exakt dieses Level über die
Engine und prüft Erfolg, Reihenfolge, Wiederholungen, Zeitablauf und
Neustart. Der Linux-CI-Player durchläuft die realen Zonen in der Welt:
`--pick walk:power-zone,walk:signal-zone,walk:extract-zone`; fordert
`outcome won` und erzeugt eine Abschlussaufnahme.

## Offen

Zielmarkierungen, sichtbare Licht- und VFX-Inszenierung, Gegner und
Gefechtsintegration, längere unabhängige Missionsräume,
Tutorial, Speichern und Laden, physische Eingabe- und Grafikabnahme.
Die kommerzielle Rechteprüfung der auszuliefernden Version bleibt offen.
