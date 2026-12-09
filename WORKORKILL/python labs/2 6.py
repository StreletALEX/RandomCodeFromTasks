import random

TRIALS = 200000

wins = 0
square_side = 2
radius = 0.5

for i in range(TRIALS):

    x = random.uniform(0, square_side)
    y = random.uniform(0, square_side)

    if (radius <= x <= square_side - radius) and \
       (radius <= y <= square_side - radius):
        wins += 1

probability = wins / TRIALS

expected_payout = probability * 1  
cost = 0.25  

print(f"Estimated probability of winning: {probability:.4f}")
print(f"Expected payout: {expected_payout:.4f} lei")
print(f"Cost of game: {cost:.2f} lei")

if expected_payout > cost:
    print("Game favors the player.")
elif expected_payout < cost:
    print("Game favors the house.")
else:
    print("Game is fair.")