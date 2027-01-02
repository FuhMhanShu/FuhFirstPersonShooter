"""Check actual Player save/load logs and preserve the original frame colours."""
from pathlib import Path
from PIL import Image


def check_run(name, expected, *, saves):
    log = Path(name + ".log").read_text(encoding="utf-8")
    assert log.count("Saved (F9 loads)") == saves, name
    assert log.count("Loaded save game at tick ") == 1, name
    loaded = log.split("Loaded save game at tick ", 1)[1]
    for diagnostic in expected:
        assert diagnostic in loaded, (name, diagnostic)
    assert "Cannot save:" not in log and "Cannot load" not in log, name
    with Image.open(name + ".ppm") as source:
        frame = source.convert("RGB")
        assert frame.size == (960, 540), name
        frame.save(name + ".png")


check_run("save-active", [
    "Native HUD: Pulse energy=5 emitted=1 charging=0",
    "Sentry requests=1 health=2 disabled=0",
    "Spawned 1, removed 0, NPCs present 1",
    "outcome playing",
], saves=1)
check_run("save-active-defeat", [
    "Native HUD: Pulse energy=3 emitted=3 charging=0",
    "Sentry requests=3 health=0 disabled=1",
    "Spawned 1, removed 1, NPCs present 0",
    "outcome playing",
], saves=0)
check_run("save-disabled", [
    "Native HUD: Pulse energy=3 emitted=3 charging=0",
    "Sentry requests=3 health=0 disabled=1",
    "Spawned 0, removed 0, NPCs present 0",
    "outcome playing",
], saves=1)
check_run("save-complete", [
    "Native HUD: Pulse energy=3 emitted=3 charging=0",
    "Sentry requests=3 health=0 disabled=1",
    "Spawned 0, removed 0, NPCs present 0",
    "Message: Geprüft.",
    "Game won:",
    "outcome won",
], saves=0)
print("Actual Player F5/F9: damaged guard restored, disabled guard not duplicated, mission completed")
