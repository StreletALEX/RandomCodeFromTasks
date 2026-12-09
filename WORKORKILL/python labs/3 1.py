import random
import math

TRIALS = 100000
lambda_rate = 6  # per hour

total_wait = 0

for _ in range(TRIALS):

    t = 0

    # generate arrivals until we pass time 50
    while t < 50:
        t += random.expovariate(lambda_rate)

    # waiting time from 50 to next arrival
    wait = t - 50
    total_wait += wait

average_wait = total_wait / TRIALS

print(f"Estimated waiting time (hours): {average_wait:.4f}")
print(f"Estimated waiting time (minutes): {average_wait * 60:.2f}")