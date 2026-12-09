import random

CODE_LENGTH = 4
DIGITS = "123456"

def generate_code():
    return [random.choice(DIGITS) for _ in range(CODE_LENGTH)]

def get_clues(secret, guess):
    black = 0
    white = 0

    secret_copy = secret.copy()
    guess_copy = guess.copy()

    # calculez bilele negre
    for i in range(CODE_LENGTH):
        if guess[i] == secret[i]:
            black += 1
            secret_copy[i] = None
            guess_copy[i] = None

    # bilele albe
    for i in range(CODE_LENGTH):
        if guess_copy[i] and guess_copy[i] in secret_copy:
            white += 1
            secret_copy[secret_copy.index(guess_copy[i])] = None

    return black, white

def play_game(secret):
    attempts = 0
    while True:
        guess = list(input("Enter your guess (4 digits 1-6): "))
        if len(guess) != CODE_LENGTH or any(d not in DIGITS for d in guess):
            print("Invalid guess. Try again.")
            continue

        attempts += 1
        black, white = get_clues(secret, guess)

        if black == CODE_LENGTH:
            print(f"Won! You solved it in {attempts} attempts.")
            break
        else:
            print("Attempt: ", attempts)
            print(f"Black pegs: {black}, White pegs: {white}\n")


mode = int(input("1. Auto\n2. Manual\nMode:  "))

if mode == 1:
    secret = generate_code()
elif mode == 2:
    secret = list(input("Enter the secret code (4 digits 1-6): "))
    print("\n" * 50) 
else:
    print("Invalid mode.")
    exit()

play_game(secret)

