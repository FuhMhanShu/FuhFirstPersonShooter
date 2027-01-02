"""Check both real Player restart paths against a genuinely fresh run.

The pinned host owns restart handling. Logs must show the expected end
state and exactly one host restart, then a fresh native/engine state.
Identical screenshots from the same invisible entrance waypoint also
verify the complete initial HUD, including both rule-owned stock values.
"""
import re
import sys
from pathlib import Path
from PIL import Image, ImageChops
from check_reticle_frame import arm_counts


def verify_log(path, end_message=None):
    text = Path(path).read_text(encoding="utf-8", errors="replace")
    # Match the host's exact marker, not e.g. an unrelated message.
    restarts = re.findall(r"^Once more\s*$", text, re.MULTILINE)
    assert len(restarts) == (1 if end_message else 0), f"{path}: wrong restart count"
    if end_message:
        before, after = re.split(r"^Once more\s*$", text, maxsplit=1, flags=re.MULTILINE)
        assert end_message in before, f"{path}: expected end state not reached before restart"
    else:
        after = text
    assert "Game won:" not in after and "Game lost:" not in after, f"{path}: fresh run ended early"
    for marker in (
        "Walked to restart-preview-anchor",
        "Native HUD: Pulse energy=6 emitted=0 charging=0",
        "Native HUD: Device pose frame=0 recovery=0 charge=0",
        "Native HUD: Station lights=10",
        "Native HUD: Sentry requests=0 health=3 disabled=0",
        "Spawned 1, removed 0, NPCs present 1",
    ):
        assert marker in after, f"{path}: missing fresh state {marker}"
    assert re.search(r"^Rules: \d+, outcome playing$", after, re.MULTILINE), f"{path}: not a fresh playing state"
    print(f"{path}: expected end, restart count and fresh native state passed")


def load_image(path):
    with Image.open(path) as source:
        image = source.convert("RGB")
    assert image.size == (960, 540), f"{path}: wrong image size"
    assert min(arm_counts(image)) >= 2, f"{path}: fresh centred reticle missing"
    return image


def main():
    fresh_log, won_log, lost_log, fresh_image, won_image, lost_image = sys.argv[1:]
    verify_log(fresh_log)
    verify_log(won_log, "Game won:")
    verify_log(lost_log, "Game lost: Schutzanzug ausgefallen.")
    baseline = load_image(fresh_image)
    for path in (won_image, lost_image):
        restarted = load_image(path)
        # Entire real frame, not a crop that could miss stale counters.
        assert ImageChops.difference(baseline, restarted).getbbox() is None, f"{path}: differs from fresh start"
        print(f"{path}: pixel-identical to fresh Player frame")


if __name__ == "__main__":
    main()
