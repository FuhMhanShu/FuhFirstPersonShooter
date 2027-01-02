# NACHTSIGNAL – Mission 01: Signalbergung (FPS-09A)

Die erste Mission ist ein kleiner, spielbarer Integrationsabschnitt und
kein vollständiger Vertical Slice. Eine verlassene Station sendet ein
instabiles Diagnosesignal. Der Spieler muss in der richtigen Reihenfolge
fünf nahbereichsbasierte Stationen passieren und einen mechanischen Wächter deaktivieren.

1. Energieversorgung am ersten KAL-Terminal aktivieren: Raum 0, Power-Zone.
2. Im benachbarten Labor den Stationswächter mit dem KAL-6 deaktivieren und am Signalterminal das Signal erfassen: Raum 1, Signal-Zone.
3. Hinter dem Wächter das Rohsignal am violetten Kalibrierterminal abgleichen: Raum 5.
4. Über den Seitengang zum türkisen Prüfterminal: Raum 6.
5. Den bernsteinbeleuchteten Servicegang durchqueren und die grün beleuchtete Schleuse erreichen: Raum 8.

Mit Schritt 1 startet ein 240-Sekunden-Zeitfenster. Zu frühes Betreten
einer späteren Zone verändert die Mission nicht; wiederholtes Betreten
startet den Timer nie neu. Schritt 5 beendet die Mission erfolgreich.
Am Signalterminal wird die Freigabe erst bei bestätigtem `Defeated`-Ereignis des
Wächters erteilt. Der vorhandene `VariableRequest` übergibt einmalig `relay-unlocked`
an die Engine-Regellogik; `zone_stay` erlaubt den Scan beim Warten im
Terminalbereich, ohne diesen erneut betreten zu müssen. Der getrennte
Wächter-Testlevel setzt keine Missionsvariable. Bei Ablauf geht das Signal verloren. Die vorhandene Engine-Regelanzeige
meldet Ziele und Abschluss in Deutsch oder Englisch.

Implementierung: `levels/signal-recovery.json` verwendet die bereits
geprüften Engine-Spiellogik-Regeln, Trigger-Prefabs und den bekannten
Dungeon-Seed 173 (Eingang 4,5 / 4,5, benachbarter Raum 4,5 / 13,5,
Portal +Z). Der echte Engine-Raumgraph hat neun Räume und zehn Portale. Der neue Weg nutzt die zusammenhängende Sequenz 0–1–5–6–3–4–7–8; die Testanker entsprechen realen Räumen. Eigene Daten und Texte, keine neue Technik, keine fremden
Spielassets. Das technische Stations-Testlevel bleibt separat (`--level station`); seit FPS-09D ist die Signalbergung regulärer Einstieg.

## Reproduzieren

```sh
./build/fuh_first_person_shooter .
```

Der CPU-Test `signal_recovery_mission` lädt exakt dieses Level über die
Engine und prüft Erfolg, Reihenfolge, Wiederholungen, Zeitablauf und
Neustart. Der Linux-CI-Player durchläuft die realen Zonen in der Welt:
Zunächst wird ohne Impuls die Blockade geprüft. Der zweite Durchlauf nutzt
die vorhandene Blickabfrage und die Primäraktion:
`--pick walk:power-zone,walk:signal-zone,pointer:primary,wait:15,pointer:primary,wait:15,pointer:primary,wait:65,walk:calibration-zone,wait:2,walk:verification-zone,wait:2,walk:nav-central,walk:nav-service,walk:nav-lock,walk:extract-zone,wait:2`;
fordert drei bestätigte Treffer, Entfernung des NPCs, beide Kalibrier-/Prüfmeldungen und `outcome won`.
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
frischen Zustand. Die Engine-Neustartkorrektur aus [#329](https://github.com/FuhMhanShu/FuhGameEngine/pull/329) wird in FPS-09D übernommen.

## FPS-09C: Bergungsroute

Der Missionsfortschritt ist in `mission-stage` (0–5) die einzige
Wahrheit. Zwei neue Stationen sind nach der Wächterfreigabe in fester
Reihenfolge erforderlich; auch ein vorzeitiges Erreichen der Schleuse
erlaubt keinen Gewinn. Die Anzeige liest den Wert direkt über `HudStock`.
Eigene Terminal-/Paneel-Anordnung, violette und türkise Orientierungspunkte,
bernsteinfarbene Serviceräume, grüne Extraktion. Keine neue Geometrie-,
Navigations- oder Renderingmethode, keine Fremdassets.
Der CPU-Test protokolliert den vom Player tatsächlich erzeugten Raumgraphen
(Topology-Hash 18349514268705425363), prüft die verbindenden Portale und
die realen Platzierungen, alle Übergänge, Überspringen und Wiederholung.
CI zeigt zusätzlich Kalibrier- und Prüfstation im Spiel. Die Sichtprüfung der ersten Route führte zur kürzeren Rohsignal-Meldung und einer stärkeren, weiter in den Raum reichenden Schleusenbeleuchtung, damit Zielanzeige und räumliche Orientierung besser lesbar bleiben. Die Zeitgrenze ist
eine vorläufige Spielbalance und kein Nachweis einer 15–30-Minuten-Spielzeit.

## FPS-09D: echter Missionsneustart

Die reguläre Startkarte ist jetzt Signalbergung, anstatt beim regulären
Start das technische Stationslevel zu öffnen. Die vorhandene
Engine-Neustart-Policy beginnt nach Sieg oder Niederlage eine frische
Kampagne auf der Manifest-Startkarte; R während der Mission bleibt
unverändert der Ladebefehl. Keine zusätzliche Spielzustandsmaschine.
Das unsichtbare `restart-preview-anchor` liegt im Eingangsraum hinter dem
Startpunkt, außerhalb der Zielzone. Es dient ausschließlich identischen
Player-Aufnahmen nach frischem Start bzw. R nach Sieg/Verlust. Die
CI verlangt den tatsächlichen Endzustand, genau einen Host-Restart,
vollen Energie-/NPC-Zustand, aktiven Spielzustand und pixelidentische
vollständige Frischstart-Bilder inklusive 4/4 Schutzanzug und 0/5 Ziele.
Die CPU-Regression prüft zusätzlich die Regelvariablen und abgeschalteten
Timer nach neuem Spiel. Siehe [ADR-007](../adr/007-engine-pin-fresh-run.md).

## Offen

Sichtbare VFX-Inszenierung, direkte NPC-Angriffe und Schadensreaktionen,
weitere unabhängige Missionen und Begegnungen,
Tutorial, Speichern und Laden, physische Eingabe- und Grafikabnahme.
Die kommerzielle Rechteprüfung der auszuliefernden Version bleibt offen.
