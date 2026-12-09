import random

def oscar_grind(num_rounds=50, initial_bankroll=0):

    bankroll = initial_bankroll
    bet = 1
    sequence_profit = 0
    history = []

    print(f"{'Round':<6} {'Out':<4} {'Bet':<5} {'Profit':<8} {'Bankroll':<10}")

    print("-" * 45)

    for i in range(num_rounds):

        outcome = random.choice(["W", "L"])

        if outcome == "W":
            bankroll += bet
            sequence_profit += bet
            bet += 1

            # cap adjustment
            if sequence_profit + bet > 1:
                bet = 1 - sequence_profit

        else:
            bankroll -= bet
            sequence_profit -= bet

        # sequence reset
        if sequence_profit >= 1:
            bet = 1
            sequence_profit = 0

        history.append((i, outcome, bet, bankroll, sequence_profit))

        print(f"{i:<6} {outcome:<4} {bet:<5} {sequence_profit:<8} {bankroll:<10}")

    return history


results = oscar_grind(30)