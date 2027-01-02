"""Reject wall-only CI frames: the original cyan panels must be visible.

This is a coarse reproducible regression check, not an aesthetic acceptance.
A human visual review of actual screenshots remains necessary.
"""
import sys
from PIL import Image

source, output, width, height = sys.argv[1:]
width, height = int(width), int(height)
image = Image.open(source).convert("RGB")
assert image.size == (width, height), image.size
# Exclude both HUD bands; the remaining cyan must come from the scene.
scene = image.crop((width // 10, height // 6, width * 9 // 10, height * 5 // 6))
# Exclude both the centre marker and the entire possible Ego model viewport.
# Neither is allowed to satisfy the station-colour check.
cx, cy = scene.width // 2, scene.height // 2
cyan = sum(g-r >= 15 and b-r >= 10
           for y in range(scene.height) for x in range(scene.width)
           if (abs(x-cx) > 24 or abs(y-cy) > 24)
           and not (x + width // 10 >= .52 * width and y + height // 6 >= .55 * height)
           for r, g, b in [scene.getpixel((x, y))])
image.save(output)
assert cyan >= 60, f"Only {cyan} cyan pixels in the scene; station details not visible"
print(f"{cyan} cyan scene pixels")
