def truth_table(expr):
    # extragerea variabelor
    variables = sorted(set(c for c in expr if c.isalpha()))

    # convertirea semnelor
    py_expr = expr.replace("!", " not ") \
                  .replace("*", " and ") \
                  .replace("+", " or ")

    # generarea combinatilor
    def generate_combinations(n):
        if n == 0:
            return [[]]
        combos = []
        for rest in generate_combinations(n - 1):
            combos.append(rest + [False])
            combos.append(rest + [True])
        return combos

    combinations = generate_combinations(len(variables))

    # Step 4: print header
    print(" | ".join(variables) + " | Result")
    print("-" * (4 * len(variables) + 10))

    # Printearea
    for combo in combinations:
        env = {}
        for i in range(len(variables)):
            env[variables[i]] = combo[i]

        result = eval(py_expr, {}, env)

        row = " | ".join("1" if env[v] else "0" for v in variables)
        print(f"{row} | {'1' if result else '0'}")

while True:
    expr = input("\nnter logical expression: ")
    truth_table(expr)