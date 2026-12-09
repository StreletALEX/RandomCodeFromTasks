import string
from collections import Counter
import os

ALPHABET = string.ascii_uppercase

COMMON_WORDS = [
    "THE","YOU", "CIPHER", "FROM", "CODE","SECRET","THIS", "AND", "FOR","FAF", "SOLVING"
]


def vigenere_decrypt(ciphertext, key):
    key = key.upper()
    plaintext = ""

    for i, c in enumerate(ciphertext):
        if c in ALPHABET:
            k = key[i % len(key)]
            p = (ord(c) - ord('A') - (ord(k) - ord('A'))) % 26
            plaintext += chr(p + ord('A'))
        else:
            plaintext += c

    return plaintext

def index_of_coincidence(text):
    N = len(text)
    freqs = Counter(text)
    return sum(f * (f - 1) for f in freqs.values()) / (N * (N - 1))


def guess_key_length(ciphertext, max_len=15):
    scores = {}

    for key_len in range(1, max_len + 1):
        ics = []
        for i in range(key_len):
            segment = ciphertext[i::key_len]
            ics.append(index_of_coincidence(segment))

        scores[key_len] = sum(ics) / len(ics)

    return max(scores, key=scores.get)

def looks_like_english(text):
    score = 0
    for word in COMMON_WORDS:
        if word in text:
            score += 1
    return score >= 2

ciphertext = "OOGNVMTNTCLUOGZSZSHTXAZGMOMEPKWDDQM"

rockyou_path = r"C:\WORKORKILL\python\lab2\rockyou.txt"

key_length = guess_key_length(ciphertext)
print("🔑 Guessed key length:", key_length)

with open(rockyou_path, "r", encoding="latin-1", errors="ignore") as file:
    for line in file:
        key = line.strip()

        # Try ONLY keys of guessed length
        if len(key) != key_length:
            continue

        plaintext = vigenere_decrypt(ciphertext, key)

        if looks_like_english(plaintext):
            print("\nKEY FOUND!")
            print("Key:", key)
            print("Decrypted message:", plaintext)
            break
        else:
            print("Tried key:", key)
