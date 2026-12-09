import json
import re

TWEETS_FILE = r"C:\WORKORKILL\python\lab3\tweets.json"
AFINN_FILE = r"C:\WORKORKILL\python\lab3\AFINN-111.txt"

afinn = {}
with open(AFINN_FILE, "r", encoding="utf-8") as f:
    for line in f:
        if not line.strip():
            continue
        word, score = line.strip().split("\t")
        afinn[word.lower()] = int(score)

word_pattern = re.compile(r"\b[a-zA-Z]+\b")
with open(TWEETS_FILE, "r", encoding="utf-8") as f:
    try:
        tweets = json.load(f)
    except json.JSONDecodeError:
        f.seek(0)
        tweets = [json.loads(line) for line in f if line.strip()]

tweet_scores = []

for tweet in tweets:
    tweet_id = tweet.get("id")
    text = tweet.get("text", "")
    tokens = word_pattern.findall(text.lower())
    score = sum(afinn.get(token, 0) for token in tokens)
    tweet_scores.append((tweet_id, score, text))

most_positive = sorted(tweet_scores, key=lambda x: x[1], reverse=True)[:10]
most_negative = sorted(tweet_scores, key=lambda x: x[1])[:10]

print("\nTOP 10 MOST POSITIVE TWEETS\n")
for tid, score, text in most_positive:
    print(f"[{score}] ID={tid}")
    print(text)
    print("-" * 60)

print("\nTOP 10 MOST NEGATIVE TWEETS\n")
for tid, score, text in most_negative:
    print(f"[{score}] ID={tid}")
    print(text)
    print("-" * 60)
