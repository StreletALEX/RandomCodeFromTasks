from openai import OpenAI

# Initialize client
client = OpenAI(
    base_url="https://openrouter.ai/api/v1",
    api_key="***REMOVED***",
)

# File paths
prompt_file = "system.txt"
info_file = "response1.json"
output_file = "output.txt"

# Read prompt and info
with open(prompt_file, "r", encoding="utf-8") as f:
    prompt_content = f.read().strip()

with open(info_file, "r", encoding="utf-8") as f:
    info_content = f.read().strip()

# Send to model
completion = client.chat.completions.create(
    extra_headers={
        "HTTP-Referer": "<>",  # Optional
        "X-Title": "<YOUR_SITE_NAME>",      # Optional
    },
    model="x-ai/grok-4-fast:free",
    messages=[
        {"role": "system", "content": "You are a helpful assistant."},
        {"role": "user", "content": prompt_content},
        {"role": "user", "content": f"My information:\n{info_content}"}
    ]
)

# Extract and save output
output_text = completion.choices[0].message.content

with open(output_file, "w", encoding="utf-8") as f:
    f.write(output_text)

print(f" Output saved to {output_file}")
