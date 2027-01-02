# KAL-6 · Impulsgerät (FPS-02A)

Fiktives Spielgerät für NACHTSIGNAL, keine Abbildung realer Waffen. Datenmodell `src/pulse_device.hpp`: sechs Energieeinheiten, Auslösen verbraucht eine Einheit, Regeneration 12 feste Ticks, manuelles Aufladen nach 54 Ticks. Keine physikalische Simulation oder Waffenmechanik aus der Realität. Zahlen sind vorläufige Spielbalance; Tests prüfen die Zustandsübergänge und Wiederholbarkeit.

`src/station_module.cpp` registriert ein natives System auf dem vorhandenen Engine-Scheduler. Linksklick bei eingefangener Maus oder alternativ F löst einen Impuls aus, R lädt auf. HUD und CI-Readout werden aus der selben ECS-Komponente abgeleitet. F bzw. R sind pro Druckflanke; Wiederholung während Sperrzeit wird abgelehnt. Texte DE/EN in `texts/`.

Die vorhandene Engine-Komponente `runtime::PointerCommands` aktiviert `pointer.primary`. Der erste Fang-Klick ist kein Impuls. Maus und F teilen dieselbe Zustandsmaschine; gemischte Eingaben in der Erholungszeit erzeugen keine Doppelaktion. [Treffer und sichtbare Abschaltung](sentry-combat.md) sowie [akustisches Feedback](device-audio.md) sind integriert. Noch offen: VFX und Save/Load.

## Nachweis

`tests/pulse_device_test.cpp` prüft Zustand ohne Engine/GL. Der Player-Smoke sendet zwei Impulse, wartet auf Aufladen und prüft das Ergebnis im nativen Readout. Keine neue Rendering-/Physikmethode oder Fremdassets; reine Spielzustandslogik.

Die kompakte Anzeige verwendet kurze, zweizeilige DE/EN-Steuerhinweise und kurze Zustandsnamen ohne Glyphen außerhalb der Engine-Pixelschrift. `device_hud_text` prüft alle echten Übersetzungen mit `pixelHudFont` und dem kompakten HUD-Layout in 640 × 360, 960 × 540 und 1280 × 720, einschließlich sichtbarer R-Ladeaktion und passender Titel. Die Korrektur beruht auf der tatsächlichen Sichtprüfung der Player-Aufnahmen von #18.
