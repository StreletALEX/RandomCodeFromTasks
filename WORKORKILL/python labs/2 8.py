import random

def adjacent_pairs(seating):
    n = len(seating)
    pairs = set()
    for i in range(n):
        a = seating[i]
        b = seating[(i + 1) % n]
        pairs.add(tuple(sorted((a, b))))
    return pairs


TRIALS = 200000
n = 10

success = 0

people = list(range(n))

for _ in range(TRIALS):

    lunch = people[:]
    dinner = people[:]
    random.shuffle(dinner)

    lunch_pairs = adjacent_pairs(lunch)
    dinner_pairs = adjacent_pairs(dinner)

    # success if NO shared edges
    if lunch_pairs.isdisjoint(dinner_pairs):
        success += 1

print("Estimated probability:", success / TRIALS)