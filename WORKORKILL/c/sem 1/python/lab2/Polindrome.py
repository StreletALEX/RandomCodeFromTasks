def shortest_palindrome(s):
    n = len(s)

    # caut primul polindrom si adaug 
    for i in range(n, -1, -1):
        prefix = s[:i]
        if prefix == prefix[::-1]:
            # adaug inversul la ce am sters la input initial
            return s[i:][::-1] + s
while True:
    print(shortest_palindrome(input("Polindrome: ")))
    print("\n")