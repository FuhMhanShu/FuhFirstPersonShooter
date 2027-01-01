# Impulsgerät: akustische Rückmeldung (FPS-02A.2)

Vier eigenständig entworfene, nichtmusikalische Soundeffekte für das KAL-6:
ein kurzer elektrischer Impuls, ein ansteigendes Laden, ein kurzes
Bereit-Signal sowie ein trockener Leerspeicher-Ton. Alle Rezepte liegen als
`.sound.json` in `assets/audio/`, mit festen Seeds, ohne externe Samples
oder fremde Musik. Die vorhandene Engine synthetisiert und mischt sie.

`device_feedback.hpp` leitet die Rückmeldung ausschließlich aus dem
tatsächlichen Zustandsübergang ab: ein akzeptierter Impuls, ein gestarteter
Ladevorgang, das Ende des Ladens oder ein leerer Speicher. Während der
Sperrzeit erklingt kein zusätzlicher Impuls. Die Engine verarbeitet
`runtime::PlaySound` und entfernt die kurzlebigen Requests.

## Prüfen

- Der CPU-Test prüft die exakte Ereignisreihenfolge einschließlich
  abgelehnter Doppel-Eingabe und einmaligem Bereit-Signal.
- Projekt-Test validiert Manifest-Version 2, Pfade, Rezept-Typen und Cue-Namen.
- `device_audio_test` lädt Manifest und Audiodefinition über die echten
  Engine-Parser und prüft jedes Rezept auf deterministische, endliche und
  nicht stumme PCM-Werte. Läuft ohne Grafik- oder Audiogerät.
- Der echte Player-Smoketest nimmt `device-smoke.wav` auf und prüft
  die Anzahl gestarteter Cues sowie die nicht stumme PCM-Wellenform.
  Kein Musikstück und keine neue Synthesetechnik.
- Auditive Abnahme bleibt nach CI separat: Messwerte ersetzen kein Hören.
