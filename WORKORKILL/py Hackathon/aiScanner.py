import socket
import time
import struct
import os
from openai import OpenAI
import pytesseract
from PIL import Image

# 1️Create the server socket
host, port = "127.0.0.1", 25001
server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server_socket.bind((host, port))
server_socket.listen(1)
print(f"Server listening on {host}:{port}")

# 2️Tesseract config
pytesseract.pytesseract.tesseract_cmd = r"C:\Program Files\Tesseract-OCR\tesseract.exe"

# 3️OCR Example
input_image = "Receit1.jpg" #FROM WAHT PHOTO
img = Image.open(input_image)
text = pytesseract.image_to_string(img, lang="eng")

# 4️OpenAI client
client = OpenAI(
    base_url="https://openrouter.ai/api/v1",
    api_key="***REMOVED***",
)

# 5️Read prompt
prompt_file = "system.txt"
with open(prompt_file, "r", encoding="utf-8") as f:
    prompt_content = f.read().strip()

# 6️Send to model
completion = client.chat.completions.create(
    extra_headers={"HTTP-Referer": "<>", "X-Title": "<YOUR_SITE_NAME>"},
    model="x-ai/grok-4-fast:free",
    messages=[
        {"role": "system", "content": "You are a helpful assistant."},
        {"role": "user", "content": prompt_content},
        {"role": "user", "content": f"My information:\n{text}"}
    ]
)

# 7️Save output
output_text = completion.choices[0].message.content
output_file = "output.txt"
with open(output_file, "w", encoding="utf-8") as f:
    f.write(output_text)

print(f"Output saved to {output_file}")