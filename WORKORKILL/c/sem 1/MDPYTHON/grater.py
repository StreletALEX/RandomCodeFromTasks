def previous_permutation(d):
    i = len(d) - 2

    while i >= 0 and d[i] <= d[i + 1]:
        i -= 1
    if i < 0:
        return False

    j = len(d) - 1
    while d[j] >= d[i]:
        j -= 1

    d[i], d[j] = d[j], d[i]
    d[i + 1:] = reversed(d[i + 1:])

    return True


def find_largest_smaller_divisible(N, M):
    digits = list(map(int, str(N)))
    while previous_permutation(digits):
        num = int("".join(map(str, digits)))

        if num % M == 0:
            return num

    return -1

N = int(input())
M = int(input())

print(find_largest_smaller_divisible(N, M))
