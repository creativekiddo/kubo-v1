from flask import Flask, request, jsonify
app = Flask(__name__)

# KUBO Brain - Full
@app.route('/')
def home():
    return "KUBO Online! Jellyfish OS v1.0"

@app.route('/chat')
def chat():
    msg = request.args.get('msg','').lower()
    if "hi" in msg or "hello" in msg:
        return "Hi da! Naan KUBO! Eppadi iruka?"
    if "name" in msg:
        return "En peru KUBO! Jellyfish maari cute!"
    if "time" in msg:
        return "Time paakanum na 3 Tap pannu da!"
    if "bye" in msg:
        return "Bye da! Aprom pesalam!"
    return "Puriyala da, vera edhavadhu sollu!"

@app.route('/reminder', methods=['POST'])
def reminder():
    data = request.json
    return jsonify({"status": "Reminder Saved!", "reminder": data})

@app.route('/theme', methods=['POST'])
def theme():
    data = request.json
    return jsonify({"status": "Theme Changed!", "theme": data.get('theme')})

app.run(host='0.0.0.0', port=5000)
