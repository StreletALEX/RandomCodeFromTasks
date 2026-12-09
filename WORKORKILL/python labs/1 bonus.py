import random
from PIL import Image

IMAGE_PATH = "image.png"
TOTAL_AREA_SQ_MI = 42.0
NUM_SAMPLES = 1000000

img = Image.open(IMAGE_PATH).convert("RGB")
width, height = img.size

print(f"Image size: {width}x{height}")

red_hits = 0

for i in range(NUM_SAMPLES):
    x = random.randint(0, width - 1)
    y = random.randint(0, height - 1)
    r, g, b = img.getpixel((x, y))
    
    if r > 150 and g < 100 and b < 100:
        red_hits += 1

mined_area = (red_hits / NUM_SAMPLES) * TOTAL_AREA_SQ_MI

print("\n")
print(f"Total Samples Thrown: {NUM_SAMPLES:,}")
print(f"Darts landing on Red: {red_hits:,}")
print(f"Estimated Mined Area: {mined_area:.2f}")