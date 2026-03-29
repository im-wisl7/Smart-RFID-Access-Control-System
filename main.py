from flask import Flask, render_template, jsonify, request
import serial
import threading

app = Flask(__name__)

# 🔌 Arduino (make sure COM6 is correct)
arduino = serial.Serial('COM6', 9600)

# 👤 USERS DATABASE
users = {
    "E9B1815": {
        "name": "User1",
        "password": "1234",
        "role": "user"
    },
    "C145C11D": {
        "name": "Admin",
        "password": "0000",
        "role": "admin"
    }
}

# 🌐 SYSTEM STATE
status = "WAITING"
user_name = "---"
current_uid = None

# 🔁 READ RFID FROM ARDUINO
def read_serial():
    global status, user_name, current_uid

    while True:
        try:
            uid = arduino.readline().decode().strip()
            print("Card UID:", uid)

            if uid in users:
                current_uid = uid
                user_name = users[uid]["name"]
                status = "ENTER PASSWORD"
            else:
                status = "DENY"
                user_name = "Unknown"
                arduino.write(b"DENY\n")

        except:
            pass

# 🏠 LOGIN PAGE
@app.route("/")
def home():
    return render_template("index.html")

# 📡 LIVE DATA
@app.route("/data")
def data():
    return jsonify({
        "status": status,
        "user": user_name
    })

# 🔐 PASSWORD CHECK (UPDATED 🚀)
@app.route("/check_password", methods=["POST"])
def check_password():
    global status, current_uid

    password = request.form.get("password")

    if current_uid:
        real_password = users[current_uid]["password"]

        if password == real_password:
            role = users[current_uid]["role"]

            # 🔥 SEND DIFFERENT SIGNALS TO ARDUINO
            if role == "admin":
                arduino.write(b"ADMIN\n")   # 👮 special sound
            else:
                arduino.write(b"ALLOW\n")   # 👤 normal sound

            # ✅ RESET SYSTEM
            current_uid = None
            status = "WAITING"

            # 🔀 REDIRECT
            if role == "admin":
                return jsonify({"redirect": "/admin"})
            else:
                return jsonify({"redirect": "/user"})
        else:
            status = "DENY"
            arduino.write(b"DENY\n")

    return jsonify({"redirect": "/"})

# 👮 ADMIN PAGE
@app.route("/admin")
def admin():
    return render_template("admin.html")

# 👤 USER PAGE
@app.route("/user")
def user():
    return render_template("user.html")

# 🚀 START SYSTEM
if __name__ == "__main__":
    thread = threading.Thread(target=read_serial)
    thread.daemon = True
    thread.start()

    app.run(debug=True, use_reloader=False)