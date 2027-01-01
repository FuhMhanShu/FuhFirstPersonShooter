# KAL-6 · Impulsgerät (FPS-02A)

Fiktives Spielgerät für NACHTSIGNAL, keine Abbildung realer Waffen. Datenmodell `src/pulse_device.hpp`: sechs Energieeinheiten, Auslösen verbraucht eine Einheit, Regeneration 12 feste Ticks, manuelles Aufladen nach 54 Ticks. Keine physikalische Simulation oder Waffenmechanik aus der Realität. Zahlen sind vorläufige Spielbalance; Tests prüfen die Zustandsübergänge und Wiederholbarkeit.

`src/station_module.cpp` registriert ein natives System auf dem vorhandenen Engine-Scheduler. F löst testweise einen Impuls aus, R lädt auf. HUD und CI-Readout werden aus der selben ECS-Komponente abgeleitet. F bzw. R sind pro Druckflanke; Wiederholung während Sperrzeit wird abgelehnt. Texte DE/EN in `texts/`.

Noch offen: Primäraktion per Maus, Kopplung an sichtbare fiktive Treffer, VFX und Save/Load. [Akustisches Feedback](device-audio.md) ist als eigener Baustein ergänzt. Das System zeigt ausdrücklich noch keine Trefferwirkung im Level.

## Nachweis

`tests/pulse_device_test.cpp` prüft Zustand ohne Engine/GL. Der Player-Smoke sendet zwei Impulse, wartet auf Aufladen und prüft das Ergebnis im nativen Readout. Keine neue Rendering-/Physikmethode oder Fremdassets; reine Spielzustandslogik.
