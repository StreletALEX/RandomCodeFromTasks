import random

def simulate_once(n=100):

    seats = list(range(n))
    random.shuffle(seats)

    available = set(range(n))

    # person 1 picks random seat
    first = random.choice(list(available))
    available.remove(first)

    # process people 2 to n-1
    for i in range(1, n - 1):

        if i in available:
            available.remove(i)
        else:
            choice = random.choice(list(available))
            available.remove(choice)

    # check last person
    return (n - 1) in available


TRIALS = 100000
success = 0

for _ in range(TRIALS):
    if simulate_once(100):
        success += 1

print("Estimated probability:", success / TRIALS)