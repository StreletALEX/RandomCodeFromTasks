import multiprocessing as mp
from itertools import product

# ---------------------------------------------------------
# Replace Boolean operators with proper Python expressions
# ---------------------------------------------------------
def replace(expr):
    out = ""
    i = 0

    while i < len(expr):
        if expr[i] == '!':
            i += 1
            while i < len(expr) and expr[i] == ' ':
                i += 1

            # If negating a group
            if i < len(expr) and expr[i] == '(':
                count = 1
                j = i + 1
                while j < len(expr) and count > 0:
                    if expr[j] == '(':
                        count += 1
                    elif expr[j] == ')':
                        count -= 1
                    j += 1
                out += " not (" + expr[i:j] + ")"
                i = j
            else:
                # Negating a single variable
                out += " not (" + expr[i] + ")"
                i += 1
        elif expr[i] == '*':
            out += " and "
            i += 1
        elif expr[i] == '+':
            out += " or "
            i += 1
        else:
            out += expr[i]
            i += 1

    return out


# ---------------------------------------------------------
# Extract variables
# ---------------------------------------------------------
def get_vars(expr):
    return sorted({ch for ch in expr if 'a' <= ch <= 'z'})


# ---------------------------------------------------------
# Worker function (multiprocessing)
# ---------------------------------------------------------
def evaluate_row(args):
    pyexpr, variables, combo = args
    env = {var: bool(combo[i]) for i, var in enumerate(variables)}
    result = eval(pyexpr, {"__builtins__": None}, env)
    return list(combo) + [int(result)]


# ---------------------------------------------------------
# Manual table printer
# ---------------------------------------------------------
def print_table(headers, rows):
    # calculate column widths
    widths = [max(len(str(item)) for item in col) for col in zip(headers, *rows)]

    # print header
    header_line = " | ".join(str(headers[i]).ljust(widths[i]) for i in range(len(headers)))
    print(header_line)
    print("-" * len(header_line))

    # print rows
    for row in rows:
        print(" | ".join(str(row[i]).ljust(widths[i]) for i in range(len(row))))


# ---------------------------------------------------------
# MAIN
# ---------------------------------------------------------
if __name__ == "__main__":
    expr = input("Enter expression: ")

    pyexpr = replace(expr)
    variables = get_vars(expr)

    combos = list(product([0, 1], repeat=len(variables)))

    # Prepare jobs
    jobs = [(pyexpr, variables, combo) for combo in combos]

    # Run on all CPU cores
    with mp.Pool(mp.cpu_count()) as pool:
        results = pool.map(evaluate_row, jobs)

    # Print manual table
    print_table(variables + [expr], results)
