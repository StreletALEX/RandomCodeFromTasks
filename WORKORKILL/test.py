import random

n = 1000000
total = 0
for i in range(0 , n):
    win = 2
    mult = 0
    while True:
        q = random.randint(0 , 1)
        if q == 1:
            mult += 1
        else:
            break
    win = win ** mult
    total += win

print(total // n)