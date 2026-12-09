import random
import matplotlib.pyplot as plt

TRIALS = 1000
N_FLIPS = 100

# store number of heads in each experiment
results = []

for _ in range(TRIALS):
    heads = 0

    for _ in range(N_FLIPS):
        if random.random() < 0.5:
            heads += 1

    results.append(heads)

freq = {n: 0 for n in range(35, 66)}

for r in results:
    if 35 <= r <= 65:
        freq[r] += 1

# convert to proportions
x = list(freq.keys())
y = [freq[n] / TRIALS for n in x]

# plot bar graph
plt.figure(figsize=(10, 5))
plt.bar(x, y)
plt.xlabel("Number of Heads (out of 100)")
plt.ylabel("Proportion of experiments")
plt.title("Distribution of Heads in 100 coin flips")
plt.xticks(range(35, 66, 2))

plt.show()