"""Check the real KAL-6 HUD instrument against the same no-HUD camera frame.

The world already contains cyan and amber. Count only pixels which change
between matched captures, in the engine's lower-right model viewport, and
require contributions from both materials. This is a regression guard, not
a judgement of visual quality.
"""
import sys
from PIL import Image


def changed_materials(shown, hidden):
    if shown.size != hidden.size:
        raise ValueError(f"mismatched frame sizes: {shown.size}/{hidden.size}")
    width, height = shown.size
    region = (int(.60 * width), int(.57 * height), width, height)
    changed = warm = cyan = 0
    for visible, baseline in zip(shown.crop(region).getdata(), hidden.crop(region).getdata()):
        if max(abs(a - b) for a, b in zip(visible, baseline)) <= 35:
            continue
        changed += 1
        red, green, blue = visible
        if red >= 90 and red >= green + 22 and green >= blue + 22:
            warm += 1
        if green >= 95 and green >= red + 30 and blue >= red + 30:
            cyan += 1
    return changed, warm, cyan


def verify(shown, hidden):
    changed, warm, cyan = changed_materials(shown, hidden)
    # Relative pixel budgets also work for the larger High capture. These
    # are deliberately conservative; the actual composition is reviewed.
    area = shown.width * shown.height
    assert changed >= area * .007, f"equipment silhouette missing: {changed}"
    assert warm >= area * .0004, f"warm safety housing missing: {warm}"
    assert cyan >= area * .00015, f"cyan diagnostics missing: {cyan}"
    return changed, warm, cyan


if __name__ == "__main__":
    with Image.open(sys.argv[1]) as visible, Image.open(sys.argv[2]) as baseline:
        result = verify(visible.convert("RGB"), baseline.convert("RGB"))
    print(f"Real Ego model: {result[0]} changed pixels, {result[1]} warm, {result[2]} cyan")
