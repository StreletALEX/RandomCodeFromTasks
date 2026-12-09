import hashlib
import random
import string

def md5_prefix_collision(prefix_hex_len=5, print_every=50000):
    seen = {}
    attempts = 0

    while True:
        attempts += 1

        # h input
        h_input = ''.join(random.choices(string.ascii_letters + string.digits, k=10))

        # hash
        h_hash = hashlib.md5(h_input.encode()).hexdigest()
        prefix = h_hash[:prefix_hex_len]

        # collision found
        if prefix in seen:
            print("Attempts:", attempts)

            print("Input 1:", seen[prefix])
            print("Input 2:", h_input)

            print("Hash 1:", hashlib.md5(seen[prefix].encode()).hexdigest())
            print("Hash 2:", h_hash)

            print(f"\nShared prefix ({prefix_hex_len*4} bits):", prefix)
            return attempts

        seen[prefix] = h_input



print("\n20-bit collision")
md5_prefix_collision(prefix_hex_len=5, print_every=50000)

print("\n40-bit collision")
md5_prefix_collision(prefix_hex_len=10, print_every=50000)