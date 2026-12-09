import random

def run_poll(actual_dem_percent, size, trials=100):
    correct_predictions = 0

    for j in range(trials):
        dvote = 0

        # Simulate the sample
        for i in range(size):
            if random.random() < actual_dem_percent:
                dvote += 1

        rvote = size - dvote

        # Pollster predicts winner from sample
        winner = "D" if dvote > rvote else "R"

        # Actual winner based on population percentages
        truewinner = "D" if actual_dem_percent > 0.5 else "R"

        if winner == truewinner:
            correct_predictions += 1

    return correct_predictions


#52% Democratic, 48% Republican
print("52% / 48%")
print("size 1000:", run_poll(0.52, 1000), "out of 100")
print("size 3000:", run_poll(0.52, 3000), "out of 100")

print()

#51% Democratic, 49% Republican
print("51% / 49%")
print("size 1000:", run_poll(0.51, 1000), "out of 100")
print("size 3000:", run_poll(0.51, 3000), "out of 100")