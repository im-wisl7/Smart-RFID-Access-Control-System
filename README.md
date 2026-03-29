# Smart-RFID-Access-Control-System

LuxEntry is a **smart access control system** that combines RFID technology, password authentication, and a web interface to simulate a **real-world hotel security system**.

---

## 🎯 Project Overview

This project demonstrates a **multi-factor authentication system** using:

- RFID card (hardware authentication)
- Password verification (software security)
- Web dashboard (user interaction)

It integrates **Arduino + Python + Web technologies** into one complete system.

---

## 🚀 Features

- 💳 RFID card scanning (MFRC522)
- 🔐 Two-factor authentication (Card + Password)
- 👮 Admin and 👤 User roles
- 🌐 Web interface (Flask)
- 🔊 Smart buzzer system:
  - Admin → premium melody
  - User → success tone
  - Denied → alert sound
- 💡 LED indicators (green/red)
- 📺 LCD display feedback
- 🎨 Modern UI (luxury design)

---

## 🧰 Technologies Used

- Arduino (C++)
- Python (Flask, PySerial)
- HTML / CSS / JavaScript
- Serial Communication

---

## 📁 Project Structure
project/
│
├── main.py
│
└── templates/
├── index.html
├── admin.html
└── user.html


---

## 🔌 Hardware Components

- Arduino Uno
- RFID Module (MFRC522)
- LCD I2C Display (16x2)
- Buzzer
- Green LED
- Red LED
- Jumper wires

---

## ⚙️ System Workflow

1. Scan RFID card
2. UID sent to Python via Serial
3. Enter password on web interface
4. System verifies user:
   - 👮 Admin → full access
   - 👤 User → limited access
5. Arduino executes result:
   - ✅ Access → LED + LCD + Sound
   - ❌ Denied → alert feedback

---

## ▶️ How to Run

1. Upload Arduino code  
2. Connect hardware  
3. Install dependencies:
   ```bash
   pip install flask pyserial
Run server:

python main.py
Open:

http://127.0.0.1:5000
👨‍💻 Author
wissal arjdal
