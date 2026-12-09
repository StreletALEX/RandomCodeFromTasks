import random

TRIALS = 100000
MAX_STEPS = 10000

total_payoff = 0

for _ in range(TRIALS):

    X = random.random()
    i = 1

    while i <= MAX_STEPS:
        Y = random.random()

        if Y > X:
            break

        i += 1

    payoff = i - 1
    total_payoff += payoff

average_payoff = total_payoff / TRIALS

print(f"Estimated average payoff: {average_payoff:.4f}")