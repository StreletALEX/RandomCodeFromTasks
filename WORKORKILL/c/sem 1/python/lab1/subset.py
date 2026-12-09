def set(b):
    # Scoatem duplicatiile
    noDuplicates = []
    for element in b:
        if isinstance(element, list):
            element.sort()
        if element not in noDuplicates:
            noDuplicates.append(element)

    # subset calculare
    result = [[]]
    for element in noDuplicates:
        temp = []
        for subset in result:
            temp.append(subset + [element])
        result = result + temp

    return result

while True:
    a = input("Enter elements: ")
    setul = eval(a)
    # print
    output = set(setul)
    print("Power Set:", output)
