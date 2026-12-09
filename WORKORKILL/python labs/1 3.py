import random

def roulette_spin():
    return random.random() < (18 / 37)


def labouchere(initial_list, max_rounds=10000):
    seq = initial_list[:]
    total_bet = 0
    rounds = 0

    while seq and rounds < max_rounds:
        rounds += 1

        # add first and last numbers 
        bet = seq[0] if len(seq) == 1 else seq[0] + seq[-1]
        total_bet += bet

        win = roulette_spin()

        if win:
            # remove first and last
            if len(seq) == 1:
                seq.pop()
            else:
                seq = seq[1:-1]
        else:
            seq.append(bet)

    return seq, total_bet, rounds


initial = [1, 2, 3, 4]

final_seq, total_bet, rounds = labouchere(initial)

print("Total money wagered:", total_bet)
print("Rounds played:", rounds)
