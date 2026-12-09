def make(n, adjacent):
    configs = []

    for i in range(n):
        for j in range(i + 1, n):
            if adjacent:
                if not (j == i + 1 or (i == 0 and j == n - 1)):
                    continue
            else:
                if (j == i + 1) or (i == 0 and j == n - 1):
                    continue

            configs.append([i, j])

    return configs


def probability(n, adjacent, spin_again):
    configs = make(n, adjacent)

    total = 0
    deaths = 0

    for bullets in configs:

        for start in range(n):

            if start in bullets:
                continue

            total += 1

            if spin_again:
                deaths += 2 / n
            else:
                next_pos = (start + 1) % n
                if next_pos in bullets:
                    deaths += 1

    return deaths / total

for n in [6, 5]:
    for adj in [True, False]:
        for spin in [True, False]:

            p = probability(n, adj, spin)

            print(
                "n =", n,
                "adjacent =", adj,
                "spin =", spin,
                ": ", round(p, 4)
            )