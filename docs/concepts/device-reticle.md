# FPS-03B – KAL-6-Fadenkreuz

Das eigene HUD-Bild hat vier kurze mintfarbene Arme auf dunkler Kontur, eine transparente Mitte und keine Beschriftung. Die Optik ist vom fiktiven KAL-6 und der Stationspalette abgeleitet. Sichtbar im normalen Ego-Spiel, nicht im Dialog oder über dem Endbanner. Es zeigt nur die Bildschirmmitte an, keine garantierte Trefferprognose.

`src/device_reticle.hpp` erzeugt das Bild einmal über `NativeModule::hudPictures` und liefert `HudReticle` (28 HUD-Einheiten). Der Engine-Host skaliert und positioniert es; die bestehende Blickabfrage und sämtliche Eingaben bleiben unverändert. Kein eigener Renderer, keine zusätzliche Eingabe, keine externen Bilder und keine neuen lokalisierbaren Zeichenfolgen.

Tests: `device_reticle_test` prüft RGBA, dunklen Rand, Layout bei 640/960/1280, transparente Mitte und Klickdurchlässigkeit. CI prüft die tatsächlichen Player-Frames bei Standard/High und im Missionsfluss inklusive Endbanner. Die Bildprüfung ist ein Entwicklungsnachweis, keine Hardware- oder kommerzielle Freigabe.
