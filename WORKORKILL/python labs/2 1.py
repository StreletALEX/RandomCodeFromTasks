import random
import matplotlib.pyplot as plt

ROLLS = 100000

count_9 = 0
count_10 = 0

frequencies = {s: 0 for s in range(3, 19)}

for _ in range(ROLLS):
    total = random.randint(1, 6) + random.randint(1, 6) + random.randint(1, 6)

    frequencies[total] += 1

    if total == 9:
        count_9 += 1
    elif total == 10:
        count_10 += 1

print(f"Sum 9:  {count_9} ")
print(f"Sum 10: {count_10} ")

sums = list(frequencies.keys())
counts = list(frequencies.values())

plt.figure(figsize=(10, 5))
plt.bar(sums, counts)
plt.xlabel("Sum of Three Dice")
plt.ylabel("Frequency")
plt.title(f"Distribution of Sums for {ROLLS:,} Rolls")
plt.xticks(sums)

plt.bar(9, frequencies[9])
plt.bar(10, frequencies[10])

plt.show()