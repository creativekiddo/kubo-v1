from flask import Flask, request
app = Flask(__name__)

@app.route('/chat')
def chat():
    msg = request.args.get('msg','')
    if "hi" in msg.lower():
        return "Hi da! Naan KUBO!"
    if "time" in msg.lower():
        return "Time paakanum na 3 Tap pannu da!"
    return "Puriyala da, thirumba sollu!"

app.run(host='0.0.0.0', port=5000)
