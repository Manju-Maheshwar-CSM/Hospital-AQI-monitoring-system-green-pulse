# pip install flask
from flask import Flask, request, jsonify

app = Flask(__name__)

rooms = {
    1: {"aqi": 0, "occupied": True},
    2: {"aqi": 0, "occupied": True},
    3: {"aqi": 0, "occupied": False},
    4: {"aqi": 0, "occupied": True},
    5: {"aqi": 0, "occupied": False},
    6: {"aqi": 0, "occupied": True},
}

@app.route("/update", methods=["POST"])
def update():
    data = request.json
    room = data["room"]
    aqi = data["aqi"]
    rooms[room]["aqi"] = aqi
    return jsonify({"status": "updated"})

@app.route("/status", methods=["GET"])
def status():
    vacant_rooms = {r: d for r, d in rooms.items() if not d["occupied"]}
    best_room = min(vacant_rooms, key=lambda r: vacant_rooms[r]["aqi"]) if vacant_rooms else None
    return jsonify({
        "rooms": rooms,
        "best_vacant_room": best_room
    })

app.run(host="0.0.0.0", port=5000)
