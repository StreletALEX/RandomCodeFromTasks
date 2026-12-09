import string
import heapq
MATRIX_PATH = r"C:\WORKORKILL\python\lab3\matrix.txt"
INFLUENCE_PATH = r"C:\WORKORKILL\python\lab3\influence.txt"
PEOPLE_INTERESTS_PATH = r"C:\WORKORKILL\python\lab3\people_interests.txt"
INTERESTS_PATH = r"C:\WORKORKILL\python\lab3\interests.txt"
BOOK_TITLE = "From T-Rex to Multi Universes: How the Internet has Changed Politics, Art and Cute Cats"

def clean_text(text):
    text = text.lower()
    text = text.translate(str.maketrans('', '', string.punctuation))
    return text
#3.1 / 3.2
def read_matrix(filename):
    matrix = []
    names = []
    with open(filename, "r") as f:
        names = f.readline().strip().split(" | ")
        for line in f:
            row = [int(x) for x in line.split() if x.isdigit()]
            matrix.append(row)
    return names, matrix

#3.3
def build_graph(matrix):
    graph = {}
    n = len(matrix)

    for i in range(n):
        graph[i] = []
        for j in range(n):
            if matrix[i][j] == 1:
                graph[i].append(j)

    return graph
def dijkstra(start, graph, n):
    dist = [float('inf')] * n
    dist[start] = 0

    pq = [(0, start)]

    while pq:
        d, node = heapq.heappop(pq)
        if d > dist[node]:
            continue

        for nei in graph[node]:
            if dist[nei] > d + 1:
                dist[nei] = d + 1
                heapq.heappush(pq, (dist[nei], nei))

    return dist
def compute_ratings(graph, n):
    ratings = [0] * n

    for person in range(n):
        dist = dijkstra(person, graph, n)

        score = 0
        for d in dist:
            if d != float('inf') and d > 0:
                score += (d - 1)

        ratings[person] = score

    return ratings

#3.4
def read_influence(filename):
    influence = {}
    with open(filename, "r") as f:
        for line in f:
            if ":" in line:
                name, rate = line.strip().split(":")
                influence[name.strip()] = float(rate.strip())
    return influence

#3.5
def read_interests(filename):
    interests = []
    with open(filename, "r") as f:
        for line in f:
            interest = line.strip().lower()  # lowercase for easy matching
            if interest:
                interests.append(interest)
    return interests
def analyse_book_interests(title, interests):
    title_lower = title.lower()
    matched = []
    for interest in interests:
        if interest in title_lower:
            matched.append(interest)
    return matched
#3.6
def read_people_interests(filename):
    people_interests = {}
    with open(filename, "r") as f:
        for line in f:
            if ":" in line:
                name, ints = line.strip().split(":")
                # split by SPACE (not comma)
                interests = ints.strip().lower().split()
                people_interests[name.strip()] = interests
    return people_interests

# print ------------
#3.1 max firend
names, matrix = read_matrix(MATRIX_PATH)
friends_count = [sum(row) for row in matrix]
max_friends = max(friends_count)
max_people = []
for i in range(len(names)):
    if friends_count[i] == max_friends:
        max_people.append(names[i])

print("3.1 Max number of friends:", max_friends)
for person in max_people:
    print("-", person)

# 3.2 Sort 
people = []
for i in range(len(names)):
    people.append([names[i], friends_count[i]])

people.sort(key=lambda x: x[1], reverse=True)
print("\n3.2 Sorted")
for person in people:
    print(person[0], ":" ,person[1])
    
#3.3 Rating
graph = build_graph(matrix)
ratings = compute_ratings(graph, len(names))

print("\n3.3 Rating:")
for i in range(len(names)):
    print(names[i], ":", ratings[i])
    
#3.4 #inlfuence
influence = read_influence(INFLUENCE_PATH)
new_ratings = []
for i, name in enumerate(names):
    posting_rate = influence.get(name, 0)  # default 0 if missing
    new_rating = ratings[i] * (0.5 * posting_rate)
    new_ratings.append([name, new_rating])

new_ratings.sort(key=lambda x: x[1], reverse=True)

print("\n3.4 Influential people sorted by rating:")
for person in new_ratings:
    print(person[0], ":", round(person[1], 2))
    
#3.5
interests = read_interests(INTERESTS_PATH)
matched = analyse_book_interests(BOOK_TITLE, interests)

print("\n3.5 Marketable interests for the book:")
if matched:
    for interest in matched:
        print(interest)
else:
    print("No specific interests matched from the list.")
    
#3.6
people_interests = read_people_interests(PEOPLE_INTERESTS_PATH)

# USE ratings from 3.4 (this is IMPORTANT per task)
ratings_dict = {name: rating for name, rating in new_ratings}

# clean book interests from 3.5
book_interests_clean = [clean_text(i) for i in matched]

final_scores = []

for person, interests in people_interests.items():
    clean_interests = [clean_text(i) for i in interests]

    matches = sum(1 for bi in book_interests_clean if bi in clean_interests)
    final_score = ratings_dict.get(person, 0) * 0.2 * matches
    final_scores.append([person, final_score])
final_scores.sort(key=lambda x: x[1], reverse=True)

print("\n3.6 Top 5 people to contact for marketing the book:")
for i, (person, score) in enumerate(final_scores[:5], start=1):
    print(f"{person}: {round(score,2)}")