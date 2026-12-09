# Program to write "hello" into a text file multiple times

i = 0
while True:
    with open("output.txt", "a") as file:  # "a" means append, not overwrite
        file.write("NIGGA  ")
        if i % 300 == 0:
         file.write("\n")
    i += 1
    
    if i == 999999:
        break

print("Finished writing 'hello' 1488 times.")
