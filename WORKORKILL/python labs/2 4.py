import random
import math

TRIALS = 100000
successes = 0

for j in range(TRIALS):

    points = sorted(random.random() for i in range(4))

    # Convert to radians
    angles = [2 * math.pi * p for p in points]
    arcs = []

    for i in range(4):
        next_i = (i + 1) % 4

        if next_i > i:
            arc = angles[next_i] - angles[i]
        else:
            arc = 2 * math.pi - angles[i] + angles[next_i]

        arcs.append(arc)

    interior = []

    for i in range(4):
        opposite_arc = arcs[(i + 1) % 4] + arcs[(i + 2) % 4]
        interior_angle = opposite_arc / 2
        interior.append(math.degrees(interior_angle))

    # Check if all angles are less than 120°
    if max(interior) < 120:
        successes += 1

probability = successes / TRIALS

print(f"Estimated probability: {probability:.4f}")