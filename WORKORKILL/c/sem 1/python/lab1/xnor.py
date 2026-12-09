def asdf(a):
    if a in ("1", "true"):
        return True
    elif a in ("0", "false"):
        return False
    
    
while True:
    a = asdf(input("Value 1: "))
    b = asdf(input("Value 2: "))
    print("Result: ", int((a and b) or (not a and not b)), "\n")
    

