"""Check the four arms of the original KAL-6 HUD marker in real Player frames.

Check separate arms, not any bright pixel in the scene. The won frame has a
banner instead. The CPU test checks the transparent center and dark outline.
"""
import sys
from PIL import Image


def arm_counts(frame):
    width, height = frame.size
    side = 28 * max(.5, min(width / 1100, height / 620))
    cx, cy = width / 2, height / 2
    counts = [0] * 4
    for y in range(int(cy - side / 2), int(cy + side / 2) + 1):
        for x in range(int(cx - side / 2), int(cx + side / 2) + 1):
            dx, dy = (x + .5 - cx) / side, (y + .5 - cy) / side
            r, g, b = frame.getpixel((x, y))
            if not (145 <= r <= 195 and g >= 235 and 195 <= b <= 235):
                continue
            if abs(dy) <= .075 and .18 <= abs(dx) <= .35:
                counts[0 if dx < 0 else 1] += 1
            if abs(dx) <= .075 and .18 <= abs(dy) <= .35:
                counts[2 if dy < 0 else 3] += 1
    return counts


if __name__ == "__main__":
    for path in sys.argv[1:-1]:
        with Image.open(path) as source:
            counts = arm_counts(source.convert("RGB"))
        assert min(counts) >= 2, f"{path}: missing/off-centre arms {counts}"
        print(f"{path}: centred marker arms {counts}")
    with Image.open(sys.argv[-1]) as source:
        counts = arm_counts(source.convert("RGB"))
    assert max(counts) == 0, f"Marker visible in mission end banner: {counts}"
    print(f"{sys.argv[-1]}: no marker with end banner")
