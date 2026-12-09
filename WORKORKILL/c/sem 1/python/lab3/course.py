def minimumSemesters(n, relations):
    prereq = [0] * (n + 1)
    graph = [[] for _ in range(n + 1)]

    for a, b in relations:
        graph[a].append(b)
        prereq[b] += 1

    semesters = 0
    taken = 0

    while True:
        current = []

        # find courses with no prerequisites
        for i in range(1, n + 1):
            if prereq[i] == 0:
                current.append(i)

        if not current:
            break

        semesters += 1

        # take all courses in this semester
        for course in current:
            prereq[course] = -1  # mark as taken
            taken += 1
            for next_course in graph[course]:
                prereq[next_course] -= 1

    return semesters if taken == n else -1

n = int(input("Enter number of courses: "))
relations_input = input("Enter relations: ")
relations = eval(relations_input)  
print("Minimum semesters needed:", minimumSemesters(n, relations))
