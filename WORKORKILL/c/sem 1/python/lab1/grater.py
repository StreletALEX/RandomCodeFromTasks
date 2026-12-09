def aranjam(d):
    i = len(d) - 2 # incepem de la al 2-lea element

    while i >= 0 and d[i] <= d[i + 1]:#vedem daca exista sectiune unde putem schimba
        i -= 1
    if i < 0: # daca nu, exit 
        return False

    j = len(d) - 1 # incepem de la urma si mutam 
    while d[j] >= d[i]:
        j -= 1

    d[i], d[j] = d[j], d[i] # swap
    d[i + 1:] = reversed(d[i + 1:])

    return True


def main(N, M):
    digits = list(map(int, str(N))) # face numarul in lista de cifre
    while aranjam(digits):
        num = int("".join(map(str, digits)))

        if num % M == 0:
            return num

    return -1

while True:
    N = int(input("Input 1: "))
    M = int(input("Input 2: "))

    print("Output: ",main(N, M), "\n")
