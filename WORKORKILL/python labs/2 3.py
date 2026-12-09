import random
import math

TRIALS = 100000
success = 0

for j in range(TRIALS):

    points = sorted(random.random() for i in range(4))
    angles = [2 * math.pi * p for p in points]

    arcs = [
        angles[(i+1)%4] - angles[i] if i < 3
        else 2*math.pi - angles[3] + angles[0]
        for i in range(4)
    ]

    ok = True

    for i in range(4):
        opposite_arc = arcs[(i+1)%4] + arcs[(i+2)%4]
        interior_angle = math.degrees(opposite_arc / 2)

        if interior_angle >= 120:
            ok = False
            break

    if ok:
        success += 1

print(success / TRIALS)