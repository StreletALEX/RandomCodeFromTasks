from selenium import webdriver
from bs4 import BeautifulSoup
import requests

url = "https://mev.sfs.md/receipt-verifier/H648000301/120.00/5622/2025-09-13"

def scrapBlogs():
    pageToScrape = requests.get(url)
    soup = BeautifulSoup(pageToScrape.text, "html.parser")
    
    # Use find_all instead of findAll
    Magazins = soup.find_all('p', attrs={'class': 'text-gray-600 text-xs'})
    
    for Magazin in Magazins:
        print(Magazin.text)

print("Hello World")
scrapBlogs()
