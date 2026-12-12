from flask import Flask, request, jsonify
import google.generativeai as genai
from gtts import gTTS
import io, os

app = Flask(__name__)

# Gemini Setup
api_key = os.environ.get("GEMINI_API_KEY")
if api_key:
    genai.configure(api_key=api_key)
    model = genai.GenerativeModel("gemini-1.5-flash")
else:
    model = None

@app.route('/api/chat')
def chat():
    msg = request.args.get('msg','')
    if model is None:
        return jsonify({"reply": "API Key illa da!"})
    prompt = f"Nee KUBO, oru cute Jellyfish Robot. Tanglish la, friendly ah, short ah reply pannu. Kelvi: {msg}"
    try:
        response = model.generate_content(prompt)
        reply = response.text
    except Exception as e:
        reply = "Sorry da, Brain busy!"
    return jsonify({"reply": reply})

@app.route('/api/speak')
def speak():
    text = request.args.get('text','Hi da!')
    tts = gTTS(text=text, lang='en', slow=False)
    buf = io.BytesIO()
    tts.write_to_fp(buf)
    buf.seek(0)
    return buf.read(), 200, {'Content-Type': 'audio/mpeg'}

@app.route('/')
def home():
    return "KUBO Online!"
