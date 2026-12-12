from flask import Flask, request, jsonify
import google.generativeai as genai
import os

app = Flask(__name__)

api_key = os.environ.get("GEMINI_API_KEY")
if api_key:
    genai.configure(api_key=api_key)
    model = genai.GenerativeModel("gemini-1.5-flash")
else:
    model = None

@app.route('/api/chat')
@app.route('/chat')
def chat():
    msg = request.args.get('msg','')
    if model is None:
        return jsonify({"reply": "API Key illa da!"})
    prompt = f"Nee KUBO, oru cute Jellyfish Robot. Tanglish la, friendly ah, short ah reply pannu. Kelvi: {msg}"
    try:
        response = model.generate_content(prompt)
        reply = response.text
    except:
        reply = "Sorry da, Brain busy!"
    return jsonify({"reply": reply})

@app.route('/')
@app.route('/api')
def home():
    return "KUBO Online!"
