# NACHTSIGNAL – Mission 01: Signalbergung (FPS-09A)

Die erste Mission ist ein kleiner, spielbarer Integrationsabschnitt und
kein vollständiger Vertical Slice. Eine verlassene Station sendet ein
instabiles Diagnosesignal. Der Spieler muss in der richtigen Reihenfolge
drei nahbereichsbasierte Stationen passieren und einen mechanischen Wächter deaktivieren.

1. Energieversorgung am ersten KAL-Terminal aktivieren: Raum 0, Power-Zone.
2. Im benachbarten Labor den Stationswächter mit dem KAL-6 deaktivieren und am Signalterminal das Signal erfassen: Raum 1, Signal-Zone.
3. Zur Eingangsschleuse zurückkehren: Extraktionszone.

Mit Schritt 1 startet ein 120-Sekunden-Zeitfenster. Zu frühes Betreten
einer späteren Zone verändert die Mission nicht; wiederholtes Betreten
startet den Timer nie neu. Schritt 3 beendet die Mission erfolgreich.
Am Signalterminal wird die Freigabe erst bei bestätigtem `Defeated`-Ereignis des
Wächters erteilt. Der vorhandene `VariableRequest` übergibt einmalig `relay-unlocked`
an die Engine-Regellogik; `zone_stay` erlaubt den Scan beim Warten im
Terminalbereich, ohne diesen erneut betreten zu müssen. Der getrennte
Wächter-Testlevel setzt keine Missionsvariable. Bei Ablauf geht das Signal verloren. Die vorhandene Engine-Regelanzeige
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
Zunächst wird ohne Impuls die Blockade geprüft. Der zweite Durchlauf nutzt
die vorhandene Blickabfrage und die Primäraktion:
`--pick walk:power-zone,walk:signal-zone,pointer:primary,wait:15,pointer:primary,wait:15,pointer:primary,wait:65,walk:extract-zone`;
fordert drei bestätigte Treffer, Entfernung des NPCs und `outcome won`.
Beide Durchläufe erzeugen echte Player-Aufnahmen.

## FPS-05A: aktives Alarmfeld und Schutzanzug

Solange der Wächter aktiv ist, speist er ein räumlich begrenztes Alarmfeld
im Signalterminalbereich. Eintritt nach der Stromaktivierung warnt und
startet einen 2-Sekunden-Takt; vier Schutzpunkte reichen für vier Impulse.
Wer zurückweicht, unterbricht das Feld. Erneuter Eintritt beginnt ein neues
Warnintervall; doppelter Eintritt ohne Austritt setzt es nicht zurück.
Die bestätigte Wächterabschaltung stoppt das Feld dauerhaft, der Scan bleibt
wie zuvor freigeschaltet. Bei Schutzpunkt 0 gehen beide Timer aus und das
Spiel meldet den Verlust. Die ursprüngliche Zeitlimit-Niederlage bleibt.

Die Spielregel ist die einzige Wahrheit für die Schutzanzeige: `HudStock`
liest `suit-integrity` über `resolveHud`; kein duplizierter Schadenszustand.
Nur Mission 01 nutzt das Feld, die getrennten Testlevel bleiben unverändert.
Eigene Regel-/HUD-Daten, bestehende Zonen-/Timer-/Variablenereignisse.
Das ist ein ortsgebundener fiktiver Wächtereffekt, kein behaupteter
NPC-Sichtstrahl oder physikalischer Gegnerangriff. Direkte Angriffe folgen separat.

CI: echte Verlustaufnahme via
`--pick walk:power-zone,walk:signal-zone,wait:550`. Der CPU-Test prüft
Warnintervall, Rückzug, Wiedereintritt, Abschaltung, Gewinn, Verlust und
frischen Zustand. Den tatsächlichen R-Neustart nach Spielende bearbeitet
[Engine #328](https://github.com/FuhMhanShu/FuhGameEngine/issues/328) getrennt.

## Offen

Sichtbare VFX-Inszenierung, direkte NPC-Angriffe und Schadensreaktionen,
längere unabhängige Missionsräume,
Tutorial, Speichern und Laden, physische Eingabe- und Grafikabnahme.
Die kommerzielle Rechteprüfung der auszuliefernden Version bleibt offen.
