import json
import nltk
nltk.download('punkt_tab')
nltk.download('averaged_perceptron_tagger_eng')
from nltk.tokenize import word_tokenize
from nltk.tag import pos_tag
from collections import Counter
import matplotlib.pyplot as plt

def load_tweets():
    with open('tweets.json', 'r', encoding='utf-8') as file:
        tweets = json.load(file)
    return tweets


def get_clean_words(text, lowercase=True):
    if lowercase:
        text = text.lower()
    words = word_tokenize(text)
    # isalpha() removes URLs, numbers, and punctuation automatically!
    return [w for w in words if w.isalpha()]


def get_tagged_words(text, lowercase=True):
    if lowercase:
        text = text.lower()
    words = word_tokenize(text)
    tagged = pos_tag(words)
    # Return only alphabetic words with their tags
    return [(word, tag) for word, tag in tagged if word.isalpha()]


#4 1
def popular_words(tweets):
    print("\n 4.1 Most Popular Words")
    
    word_counts = Counter()
    
    for tweet in tweets:
        words = get_clean_words(tweet['text'])
        word_counts.update(words)
    
    for word, count in word_counts.most_common(10):
        print(f"{word} {count}")


# 4 2
def frequent_nouns(tweets):
    print("\n 4.2 Most Frequent Nouns")
    
    noun_counts = Counter()
    
    # NN = singular noun, NNS = plural noun
    noun_tags = ['NN', 'NNS']
    
    for tweet in tweets:
        tagged = get_tagged_words(tweet['text'])
        for word, tag in tagged:
            if tag in noun_tags:
                noun_counts[word] += 1
    
    for word, count in noun_counts.most_common(10):
        print(f"{word} {count}")


# 4 3
def frequent_proper_nouns(tweets):
    print("\n 4.3 Most Frequent Proper Nouns")
    
    proper_noun_counts = Counter()
    
    # NNP = proper noun singular, NNPS = proper noun plural
    proper_noun_tags = ['NNP', 'NNPS']
    
    for tweet in tweets:
        # Don't lowercase - proper nouns should keep their capitalization
        text = tweet['text']
        words = word_tokenize(text)
        tagged = pos_tag(words)
        
        for word, tag in tagged:
            if tag in proper_noun_tags:
                # Make sure it starts with a letter
                if len(word) > 0 and word[0].isalpha():
                    proper_noun_counts[word] += 1
    
    for word, count in proper_noun_counts.most_common(10):
        print(f"{word} {count}")

#4 4
def frequency_chart(tweets):
    print("\n 4.4 Word Frequency by Month")
    
    word = input("Enter a word: ").lower()
    
    monthly_counts = {}
    
    for tweet in tweets:
        words = get_clean_words(tweet['text'])
        
        if word in words:
            # Your date format is "2022-11-11 09:09:19 +0000"
            # Taking the first 7 characters gives exactly "2022-11"
            date = tweet['created_at']
            month = date[:7]
            
            if month in monthly_counts:
                monthly_counts[month] += 1
            else:
                monthly_counts[month] = 1
    
    if not monthly_counts:
        print(f"Word '{word}' not found in any tweet")
        return
    
    # Sort months in order
    sorted_months = sorted(monthly_counts.keys())
    counts = [monthly_counts[m] for m in sorted_months]
    
    # Create the bar chart
    plt.figure(figsize=(10, 6))
    plt.bar(range(len(sorted_months)), counts, color='skyblue')
    
    plt.xlabel('Month')
    plt.ylabel('Frequency')
    plt.title(f'Frequency of "{word}" by Month')
    
    # Set x-axis labels
    plt.xticks(range(len(sorted_months)), sorted_months, rotation=45)
    
    # Add value labels on top of bars
    for i, count in enumerate(counts):
        plt.text(i, count + 0.1, str(count), ha='center')
    
    plt.tight_layout()
    plt.show()

#4 5
def popularity_nouns(tweets):
    print("\n 4.5 Most Popular Nouns")
    
    noun_data = {}  # Will store: {noun: {freq, retweets, likes}}
    noun_tags = ['NN', 'NNS']
    
    # Calculate total retweets and likes for normalization
    total_retweets = 0
    total_likes = 0
    
    for tweet in tweets:
        total_retweets += tweet['retweets']
        total_likes += tweet['likes']
    
    # Collect data for each noun
    for tweet in tweets:
        tagged = get_tagged_words(tweet['text'])
        
        retweets = tweet['retweets']
        likes = tweet['likes']
        
        for word, tag in tagged:
            if tag in noun_tags:
                # Initialize if first time seeing this noun
                if word not in noun_data:
                    noun_data[word] = {'freq': 0, 'retweets': 0, 'likes': 0}
                
                # Add to counts
                noun_data[word]['freq'] += 1
                noun_data[word]['retweets'] += retweets
                noun_data[word]['likes'] += likes
    
    # Calculate popularity rating for each noun
    # Formula: frequency * (1.4 + normRetweet) * (1.2 + normLikes)
    popularity = {}
    
    for noun, data in noun_data.items():
        # Normalized values (between 0 and 1)
        norm_retweets = data['retweets'] / total_retweets if total_retweets > 0 else 0
        norm_likes = data['likes'] / total_likes if total_likes > 0 else 0
        
        # Calculate rating
        rating = data['freq'] * (1.4 + norm_retweets) * (1.2 + norm_likes)
        popularity[noun] = rating
    
    # Sort by popularity (highest first) and get top 10
    sorted_nouns = sorted(popularity.items(), key=lambda x: x[1], reverse=True)[:10]
    
    for noun, rating in sorted_nouns:
        print(f"{noun} {rating:.2f}")


#4 6
def suggest_words(tweets):
    print("\n 4.6 Word Suggestions")
    
    prefix = input("Enter uncompleted word: ").lower()
    
    # Build word frequency dictionary
    word_counts = Counter()
    
    for tweet in tweets:
        words = get_clean_words(tweet['text'])
        word_counts.update(words)
    
    # Find all words that start with the prefix
    suggestions = []
    
    for word, count in word_counts.items():
        if word.startswith(prefix):
            suggestions.append((word, count))
    
    # Sort by frequency (highest first)
    suggestions.sort(key=lambda x: x[1], reverse=True)
    
    # Show top 3 suggestions
    for word, count in suggestions[:3]:
        print(f"{word} ({count})")


#4 7
def suggest_next_words(tweets):
    print("\n 4.7 Next Word Suggestions")
    
    word = input("Enter a word: ").lower()
    
    next_word_counts = Counter()
    
    for tweet in tweets:
        words = get_clean_words(tweet['text'])
        
        # Go through words and find the input word
        for i in range(len(words) - 1):
            if words[i] == word:
                # The next word is a suggestion
                next_word = words[i + 1]
                next_word_counts[next_word] += 1
    
    # Show top 3 suggestions
    for next_word, count in next_word_counts.most_common(3):
        print(f"{next_word} ({count})")


tweets = load_tweets()
print(f"Loaded {len(tweets)} tweets\n")

while True:
    print("1.  4.1 - Most popular words")
    print("2.  4.2 - Most frequent nouns")
    print("3.  4.3 - Most frequent proper nouns")
    print("4.  4.4 - Word frequency chart")
    print("5.  4.5 - Most popular nouns")
    print("6.  4.6 - Word suggestions (auto-complete)")
    print("7.  4.7 - Next word suggestions")
    print("0.  Exit")
    
    choice = input("\nEnter your choice: ")
    
    if choice == '1':
        popular_words(tweets)
    elif choice == '2':
        frequent_nouns(tweets)
    elif choice == '3':
        frequent_proper_nouns(tweets)
    elif choice == '4':
        frequency_chart(tweets)
    elif choice == '5':
        popularity_nouns(tweets)
    elif choice == '6':
        suggest_words(tweets)
    elif choice == '7':
        suggest_next_words(tweets)
    elif choice == '0': 
        break
    else:
        print("Invalid.")
