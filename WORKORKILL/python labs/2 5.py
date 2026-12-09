import random

FAMILIES = 100000

#1 boy
total_children_1 = 0

for i in range(FAMILIES):
    children = 0

    while True:
        children += 1

        # 0 = girl, 1 = boy
        if random.randint(0, 1) == 1:
            break

    total_children_1 += children

average_1 = total_children_1 / FAMILIES

# atlest 1 boy and 1 girl
total_children_2 = 0

for i in range(FAMILIES):
    children = 0
    has_boy = False
    has_girl = False

    while not (has_boy and has_girl):
        children += 1

        if random.randint(0, 1) == 1:
            has_boy = True
        else:
            has_girl = True

    total_children_2 += children

average_2 = total_children_2 / FAMILIES

extra_children = total_children_2 - total_children_1

print("1 Boy")
print(f"Avg children per family = {average_1:.3f}")

print("\nAt least 1 boy and 1 girl")
print(f"Avg children per family = {average_2:.3f}")

print(f"\nExtra children in {FAMILIES:,} families = {extra_children:,}")