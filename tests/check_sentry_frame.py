"""Check the real frame for the original orange sentry sensors (not HUD)."""
import sys
from PIL import Image

source, output = sys.argv[1:]
image = Image.open(source).convert("RGB")
assert image.size == (960, 540), image.size
image.save(output)
center = image.crop((384, 120, 576, 390))
orange = sum(r >= g + 24 and g >= b + 8 for r, g, b in center.getdata())
assert orange >= 12, f"Only {orange} orange pixels in the central scene"
print(f"{orange} orange central scene pixels")
