def min_cost_strong_password(password):
    n = len(password)
# caracrerele necesare
    has_lower = has_upper = has_digit = False
    for c in password:
        if 'a' <= c <= 'z':
            has_lower = True
        elif 'A' <= c <= 'Z':
            has_upper = True
        elif '0' <= c <= '9':
            has_digit = True
# ce nu are
    missing_types = 0
    if not has_lower:
        missing_types += 1
    if not has_upper:
        missing_types += 1
    if not has_digit:
        missing_types += 1
    echo_replacements = 0
    i = 0
    # calculam echo
    while i < n:
        j = i
        while j < n and password[j] == password[i]:
            j += 1
        length = j - i
        echo_replacements += length // 2
        i = j

    cost = 0
    # insertion
    if n < 6:
        inserts = 6 - n
        cost += inserts * 2
        echo_replacements = max(0, echo_replacements - inserts)
        missing_types = max(0, missing_types - inserts)

        cost += max(echo_replacements, missing_types)
        return cost
    # daca e prea lunga
    if n > 20:
        deletes = n - 20
        cost += deletes * 3
        n = 20
        echo_replacements = min(echo_replacements, n // 2)

    cost += max(echo_replacements, missing_types)
    return cost

password = input("Enter password: ")
print("Minimum cost:", min_cost_strong_password(password))
