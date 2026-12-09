from PIL import Image, ImageDraw

def draw_sierpinski(draw, x, y, size, depth):
    if depth == 0:
        # deseneaza patratul in green
        draw.rectangle([x, y, x + size - 1, y + size - 1], fill="green")
        return
# imarte un patrat in 9x9
    new_size = size // 3
# daca ajunge in centru ii da skip
    for i in range(3):
        for j in range(3):
            if i == 1 and j == 1:
                continue
            draw_sierpinski(draw, x + i * new_size, y + j * new_size, new_size, depth - 1)

while True:
    n = int(input("Enter depth n: "))
    size = 3 ** n

    img = Image.new("RGB", (size, size), "white")
    draw = ImageDraw.Draw(img)
    draw_sierpinski(draw, 0, 0, size, n)

    filename = f"carpet_{n}.png"
    img.save(filename)
    print(f"Image saved as {filename}\n")
