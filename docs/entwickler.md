# Entwickler-Dokumentation

`engine.commit` enthält den festgepinnten Engine-Stand. `tools/build.sh` holt diese Revision in einen dedizierten Checkout; lokale Engine-Arbeit nicht überschreiben. CMake ab 3.20, C++17.

```sh
bash tools/build.sh -DFUHGL_LINUX_BACKEND=EGL
ctest --test-dir build --output-on-failure
FUHGL_BACKEND=surfaceless EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 \
  ./build/fuh_first_person_shooter . --quality standard --once --size 960x540 --screenshot smoke.ppm
```

Player und Editor nutzen denselben Host; Editor: `./build/fuh_first_person_shooter --editor .`.
Linux CI führt Datenprüfungen und einen echten Render-Smoke aus. GPU-Messung, Windows/macOS und visuelle Abnahme werden separat ergänzt. Das erste Level dient ausschließlich als Integrationsprüfstand.

## Audio-Prüfung

Die CI nimmt echte Spielausgabe per `--audio device-smoke.wav` auf, prüft Cue-Zähler und PCM-Daten. [Soundkonzept](concepts/device-audio.md). Die letzte Upstream-Prüfung am 01.01.2027 ergab Engine main `3653a54` (relative Maussteuerung), Grafik main `7dfe69e`, Core main `c4995a6` (Pointer Lock). Die aktuelle Spiel-Pin-Kombination bleibt bis zum separaten geprüften Update unverändert; die Audio-API war bereits darin vorhanden.

## Upstream-Prüfung (01.01.2027)

- FuhGameEngine main: `43f035ed811c270a33f63f419034a5da01d92bd0` – entspricht dem Spiel-Pin. CIN-Zwischenszenen bereits enthalten; für Missionen später nutzen.
- FuhGlGraphics main: `7dfe69e4031e9634358bc7e568c9505d6d7f49e4` – identisch mit dem Grafik-Pin.
- FuhGLCore main: `2e3d0b40dc4c1d09cab72ea8a1247c07a22ecc06` – ein Commit vor dem eingebundenen Stand, API-Vergleich meldet keine Dateiänderungen. Kein Update erforderlich.
- FPS-00: tatsächliches Standard-Renderbild und Smoke bestanden, keine GPU-Leistungsabnahme.

- FPS-07A: unveränderte Pins; erneute Prüfung am 01.01.2027: Engine main weiterhin 43f035e, Grafik main 7dfe69e, Core main 2e3d0b4. Die Ego-Kamera und relative Zeigersteuerung sind in getrennten PRs noch nicht freigegeben. Vor Übernahme neuen Pin und CI prüfen. Stationsmodell verwendet nur bereits verfügbare APIs.
- `station_models_test` prüft die CPU-Meshdaten. Der CI-Smoke erzeugt zusätzlich `station-high.png` (1280 × 720, Qualität angefordert: high, tatsächliches Profil anhand Log prüfen). Keine Leistungsabnahme per Software-GPU.

- FPS-09A: separate Spielmission `--level signal-recovery`; `signal_recovery_mission` prüft die tatsächliche Engine-Regellogik. CI durchläuft die Zonen zusätzlich im Player, mit `mission-clear.png` als Abschlussbild. Upstream erneut am 01.01.2027 geprüft: Engine main d8eec82 (Duck-Kollisionsprofil hinzugekommen), Grafik und Core unverändert gegenüber a917668/c4995a6; der gemergte FPS-01-Pin a917668 wird verwendet, Ducken bleibt bis zu seiner vollständigen Integration separat.

- FPS-03A: [Stationswächter](concepts/station-sentry.md) im getrennten `sentry-lab` mit reproduzierbarem echten Player-Smoke und CPU-Tests. Gegnerkampf noch nicht verbunden.

- FPS-02B: [Blickabfrage und Impulstreffer](concepts/sentry-combat.md), [Engine-Pin ADR-003](adr/003-engine-pin-eye-aim.md). Testlevel und tatsächlicher Player-Smoke prüfen bestätigte Deaktivierung durch drei Impulse.
