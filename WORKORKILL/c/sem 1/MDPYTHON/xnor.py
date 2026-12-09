# while True:
#     a = int(input())
#     b = int(input())
#     if (a in (0, 1)) and (b in (0, 1)):
#         break

# # print((a and b) or (not a and not b))
# print(bool(a == b))

def asdf(a):
    if a in ("1", "true"):
        return True
    elif a in ("0", "false"):
        return False
    
    
while True:
    a = asdf(input())
    b = asdf(input())
    print("Result: ", int(a == b))
    

