import random

DAYS = 365
RIDES = 2 * DAYS
TRIALS = 50000

ticket_price = 7

def simulate_year():

    fines = 0
    offenses = 0
    jora_cost = 0

    for _ in range(RIDES):

        # 2% chance: must pay
        if random.random() < 0.02:
            jora_cost += ticket_price
            continue

        # 5% chance caught
        if random.random() < 0.05:
            offenses += 1

            if offenses == 1:
                fines += 50
            elif offenses == 2:
                fines += 200
            else:
                fines += 300

    return fines + jora_cost


total_jora = 0
total_student = 0

for _ in range(TRIALS):
    total_jora += simulate_year()
    total_student += RIDES * ticket_price

print("Expected Jora cost:", total_jora / TRIALS)
print("Expected student cost:", total_student / TRIALS)