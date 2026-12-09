data = input("Enter input: ")

elementele = eval(data.split('=')[1].strip())

r = [[]]

for num in elementele:
    temp = []
    for set in r:
        temp.append(set + [num])
    r.extend(temp)

print("\n")
print(r)