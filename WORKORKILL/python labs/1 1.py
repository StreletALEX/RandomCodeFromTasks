import random

def play_game():
    j = 1
    while random.random() < 0.5:
        j += 1
    return 2 ** j

def simulate_plays(num_plays):
    total = 0
    for _ in range(num_plays):
        total += play_game()
    return total / num_plays

fee = float(input("Enter entry fee: "))

play_counts = [10, 100, 1000, 10000, 100000, 1000000]

print("\nNumber of Plays | Avg Payout | Avg Profit")
print("-" * 45)

for n in play_counts:
    avg = simulate_plays(n)
    profit = avg - fee
    print(f"{n:<15} | ${avg:<10.2f} | ${profit:<10.2f}")