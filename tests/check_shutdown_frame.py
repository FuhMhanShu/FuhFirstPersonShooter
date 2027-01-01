"""Compare real, fixed-camera player frames before and after the shutdown."""
import sys
from PIL import Image

before = Image.open(sys.argv[1]).convert("RGB")
after = Image.open(sys.argv[2]).convert("RGB")
assert before.size == after.size == (960, 540)
after.save(sys.argv[3])
region = (384, 120, 576, 390)  # central enemy, not the HUD or wall-panel amber LEDs
def orange_pixels(frame):
    return sum(r > 150 and g < 150 and r > g + 50 and g > b + 20
               for r, g, b in frame.crop(region).getdata())
lit, dark = orange_pixels(before), orange_pixels(after)
assert lit >= 100, f"Missing lit sensor: {lit}"
assert dark <= lit // 4, f"Shutdown sensor still lit: {dark}/{lit}"
changed = sum(max(abs(a - b) for a, b in zip(p, q)) > 20
              for p, q in zip(before.crop(region).getdata(), after.crop(region).getdata()))
assert changed >= 500, f"Shutdown did not visibly change the frame: {changed}"
print(f"Sensor pixels {lit} -> {dark}; {changed} changed scene pixels")
