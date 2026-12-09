import random
import math

TRIALS = 200000

R = 10

upper_count = 0

right_and_upper = 0
r_less_5 = 0
r_greater_5 = 0
near_point = 0

for _ in range(TRIALS):

    # uniform point in circle using polar method
    r = R * math.sqrt(random.random())
    theta = 2 * math.pi * random.random()

    x = r * math.cos(theta)
    y = r * math.sin(theta)

    # condition: upper half
    if y >= 0:
        upper_count += 1

        # 1. right half
        if x >= 0:
            right_and_upper += 1

        # 2. distance < 5
        if r < 5:
            r_less_5 += 1

        # 3. distance > 5
        if r > 5:
            r_greater_5 += 1

        # 4. within 5 of (0,5)
        if math.sqrt((x - 0)**2 + (y - 5)**2) < 5:
            near_point += 1


print("P(right | upper):", right_and_upper / upper_count)
print("P(r < 5 | upper):", r_less_5 / upper_count)
print("P(r > 5 | upper):", r_greater_5 / upper_count)
print("P(within 5 of (0,5) | upper):", near_point / upper_count)