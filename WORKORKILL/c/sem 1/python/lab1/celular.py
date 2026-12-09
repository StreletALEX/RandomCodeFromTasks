from PIL import Image
import random

CELL_COUNT = 200       # number of cells in a row
GENERATIONS = 200      # number of generations (rows)

import random

ALIVE_COLOR = (
    random.randint(50, 255),
    random.randint(50, 255),
    random.randint(50, 255)
)

DEAD_COLOR = (
    random.randint(200, 255),
    random.randint(200, 255),
    random.randint(200, 255)
)

# rule 110
RULE = {
    (1, 1, 1): 0,
    (1, 1, 0): 1,
    (1, 0, 1): 1,
    (1, 0, 0): 0,
    (0, 1, 1): 1,
    (0, 1, 0): 1,
    (0, 0, 1): 1,
    (0, 0, 0): 0
}

# # rule 184
# RULE = {
#     (1, 1, 1): 1,
#     (1, 1, 0): 0,
#     (1, 0, 1): 1,
#     (1, 0, 0): 1,
#     (0, 1, 1): 1,
#     (0, 1, 0): 0,
#     (0, 0, 1): 0,
#     (0, 0, 0): 0
# }


# cell size
while True:
    try:
        CELL_SIZE = int(input("Enter cell size in pixels: "))
        if CELL_SIZE > 0:
            break
        else:
            print("Please enter a positive integer.")
    except ValueError:
        print("Invalid input. Enter a number.")

print("\nChoose starting pattern:")
print("1. Random")
print("2. One pixel at the beginning")
print("3. One pixel in the middle")
print("4. One pixel at the end")
while True:
    try:
        Fgen = int(input("Input: "))
        if Fgen in [1, 2, 3, 4]:
            break
        else:
            print("Please enter a number between 1 and 4.")
    except ValueError:
        print("Invalid input. Enter a number.")

match Fgen:
    case 1:  # Random
        cells = [random.choice([0, 1]) for _ in range(CELL_COUNT)]
    case 2:  # Pixel at the beginning
        cells = [1] + [0] * (CELL_COUNT - 1)
    case 3:  # Pixel in the middle
        cells = [0] * (CELL_COUNT // 2) + [1] + [0] * (CELL_COUNT - (CELL_COUNT // 2) - 1)
    case 4:  # Pixel at the end
        cells = [0] * (CELL_COUNT - 1) + [1]

# img size
x = CELL_COUNT * CELL_SIZE
y = GENERATIONS * CELL_SIZE

image = Image.new("RGB", (x, y), "white")
pixels = image.load()

# genereaza celula de jos
def next_generation(cells):
    new_cells = []
    for i in range(len(cells)):
        left = cells[i - 1]
        center = cells[i]
        right = cells[(i + 1) % len(cells)]
        new_cells.append(RULE[(left, center, right)])
    return new_cells

#print
for y in range(GENERATIONS):
    for x in range(CELL_COUNT):
        color = ALIVE_COLOR if cells[x] == 1 else DEAD_COLOR
        for dy in range(CELL_SIZE):
            for dx in range(CELL_SIZE):
                pixels[x * CELL_SIZE + dx, y * CELL_SIZE + dy] = color
    cells = next_generation(cells)


image.save("Photo.png")
print("\nImage saved")
