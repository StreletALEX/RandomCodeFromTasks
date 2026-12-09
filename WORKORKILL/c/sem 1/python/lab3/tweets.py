import json
import re
from collections import Counter
FILE_PATH = r"C:\WORKORKILL\python\lab3\tweets.json"
with open(FILE_PATH, "r", encoding="utf-8") as f:
    tweets = json.load(f)

hashtags = []

for tweet in tweets:
    text = tweet.get("text", "")
    tags = re.findall(r"#\w+", text)
    hashtags.extend(tag.lower() for tag in tags)

counter = Counter(hashtags)

print("\nTop 10 Most Popular Hashtags:\n")
for tag, count in counter.most_common(10):
    print(f"{tag}: {count}")


