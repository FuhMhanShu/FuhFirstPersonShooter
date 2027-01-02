"""Check actual Player captures of state-driven KAL-6 poses.

Native readout verifies the tick-derived frame index separately. Here the
lower-right viewport must visibly change while the centred marker survives.
No generated fixture replaces a real Player image or human sight review.
"""
import sys
from PIL import Image
from check_device_model_frame import verify
from check_reticle_frame import arm_counts


def changed(a, b):
    if a.size != b.size:
        raise ValueError(f"mismatched frame sizes: {a.size}/{b.size}")
    width, height = a.size
    viewport = (int(.60 * width), int(.57 * height), width, height)
    return sum(max(abs(x - y) for x, y in zip(left, right)) > 35
               for left, right in zip(a.crop(viewport).getdata(), b.crop(viewport).getdata()))


def read(path):
    with Image.open(path) as source:
        return source.convert("RGB")


def main():
    ready, no_hud, pulse, charge, returned = map(read, sys.argv[1:])
    area = ready.width * ready.height
    for name, image in (("ready", ready), ("pulse", pulse), ("charge", charge), ("returned", returned)):
        assert image.size == ready.size, f"{name}: mismatched resolution"
        assert min(arm_counts(image)) >= 2, f"{name}: centre marker missing or obstructed"
        verify(image, no_hud)
    # The same stationary camera after charging shows the original pose.
    # Allow a small rendering difference; active poses must be conspicuous.
    reset_difference = changed(ready, returned)
    assert reset_difference <= area * .001, f"ready pose did not return: {reset_difference} pixels"
    for name, left, right in (("pulse", pulse, ready), ("charge", charge, ready),
                              ("pulse vs charge", pulse, charge)):
        difference = changed(left, right)
        assert difference >= area * .003, f"{name}: pose not visibly distinct ({difference} pixels)"
        print(f"{name}: {difference} changed viewport pixels")
    print(f"Return to original ready pose: {reset_difference} changed viewport pixels")


if __name__ == "__main__":
    main()
