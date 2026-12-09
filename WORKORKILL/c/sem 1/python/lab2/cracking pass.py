import string

ALPHABET = string.ascii_uppercase

COMMON_WORDS = [
    "THE","YOU", "CIPHER", "FROM", "CODE","SECRET","THIS", "AND", "FOR","FAF", "SOLVING"
]


def vigenere_decrypt(ciphertext, key):
    key = key.upper()
    plaintext = ""
 # P = (C - K) mod 26,
    for i, c in enumerate(ciphertext):
        if c in ALPHABET:
            k = key[i % len(key)]
            p = (ord(c) - ord('A') - (ord(k) - ord('A'))) % 26
            plaintext += chr(p + ord('A')) 
        else:
            plaintext += c

    return plaintext


def looks_like_english(text):
    score = 0
    for word in COMMON_WORDS:
        if word in text:
            score += 1
    return score >= 2   # daca sunt minim 2 cuvinte 


ciphertext = "OOGNVMTNTCLUOGZSZSHTXAZGMOMEPKWDDQM"
# brute force
rockyou_path = r"C:\WORKORKILL\python\lab2\rockyou.txt"
with open(rockyou_path, "r", encoding="latin-1", errors="ignore") as file:
    for line in file:
        key = line.strip()

        # selectarea
        if len(key) < 3 or len(key) > 15:
            continue

        plaintext = vigenere_decrypt(ciphertext, key)

        if looks_like_english(plaintext):
            print("Key found:", key)
            print("Decrypted message:", plaintext)
            break
        else:
            print("Tried key:", key)
