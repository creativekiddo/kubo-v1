# Pazhaya Route - THAPPU
# @app.route('/api/chat')

# Pudhu Route - CORRECT - Rendum vechidalam!
@app.route('/api/chat')
@app.route('/chat')
def chat():
    msg = request.args.get('msg','')
    # ... same code
    return jsonify({"reply": reply})

@app.route('/api/speak')
@app.route('/speak')
def speak():
    # ... same code
    pass

@app.route('/')
@app.route('/api')
def home():
    return "KUBO Online!"
