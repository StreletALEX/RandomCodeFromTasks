def prime(n):
    if n <= 1:
        return False
    for i in range(2, n):
        if n % i == 0:
            return False
    return True

def gcd(a, b):
    while b != 0:
        a, b = b, a % b
    return a

# mod invers
def mod_inverse(e, phi):
    for d in range(1, phi):
        if (e * d) % phi == 1:
            return d
    return None

# 2 nr prime
p = int(input("First prime num: "))
q = int(input("second prime num: "))

if not prime(p) or not prime(q):
    print("p and q must be prime")
    exit()

n = p * q
phi = (p - 1) * (q - 1)

#gasim e
e = 2
while e < phi:
    if gcd(e, phi) == 1:
        break
    e += 1
    
# calcularea lui d
d = mod_inverse(e, phi)

print("Public Key (e, n):", (e, n))
print("Private Key (d, n):", (d, n))

def encrypt(message, e, n):
    encrypted = []
    for char in message:
        encrypted.append(pow(ord(char), e, n))
    return encrypted

def decrypt(cipher, d, n):
    decrypted = ""
    for num in cipher:
        decrypted += chr(pow(num, d, n))
    return decrypted

message = input("Enter message: ")

cipher_text = encrypt(message, e, n)
print("Encrypted:", cipher_text)

plain_text = decrypt(cipher_text, d, n)
print("Decrypted:", plain_text)
