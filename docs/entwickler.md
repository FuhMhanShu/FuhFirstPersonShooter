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
