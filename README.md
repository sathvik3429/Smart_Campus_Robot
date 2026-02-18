# 🏫 JITS Smart Campus Automation System

This repository contains a complete **Smart Campus Automation System** that combines:

- 🤖 Campus Autonomous Navigation Robot (Hardware Project)
- 💻 JITS Campus Management Web System with AI Chatbot

The project integrates robotics, embedded systems, and intelligent web technologies to improve campus automation and management.

---

# 🤖 Campus Autonomous Navigation Robot

## 📌 Project Overview

The Campus Autonomous Robot is designed to navigate inside a campus environment automatically. The robot follows a predefined path:

Start → Class A → Class B → Class C → Return to Start

It detects obstacles using an ultrasonic sensor and prevents collisions by stopping and alerting through LEDs and a buzzer.

---

## ⚙️ Working Principle

- The ultrasonic sensor continuously measures distance.
- If distance > 25 cm:
  - Robot moves forward
  - Green LED turns ON
- If distance ≤ 25 cm:
  - Robot stops immediately
  - Red LED turns ON
  - Buzzer activates
- The robot makes right turns to move between Class A, B, and C.
- Distance values are displayed on the Serial Monitor.

---

## ✨ Robot Features

- Autonomous movement
- Obstacle detection (< 25 cm)
- LED status indication
- Buzzer alert system
- Predefined campus route
- Real-time distance monitoring

---

## 🧩 Hardware Components

- Arduino (UNO / Nano)
- Ultrasonic Sensor (HC-SR04)
- Motor Driver (L298N / L293D)
- DC Motors
- Robot Chassis
- Red LED
- Green LED
- Buzzer
- External Battery / Power Supply

---

## 🔌 Robot Pin Configuration

| Component | Arduino Pin |
|------------|-------------|
| IN1        | 2           |
| IN2        | 3           |
| IN3        | 4           |
| IN4        | 7           |
| ENA        | 5           |
| ENB        | 6           |
| TRIG       | 8           |
| ECHO       | 9           |
| Red LED    | 10          |
| Green LED  | 11          |
| Buzzer     | 13          |

---

## 📷 Robot Setup

![Campus Robot](roboimage.jpeg)


---


# 💻 JITS Campus Management System

## 📌 Project Overview

The JITS Campus Management System is a web-based platform designed to manage campus activities efficiently. It provides role-based access for Students, Teachers, and HODs along with an intelligent AI-powered chatbot for instant assistance.

---

## 🚀 Features

### 🎓 Role-Based Access

#### 👨‍🎓 Students
- View academic calendar
- Check fee structure
- Use AI chatbot support

#### 👩‍🏫 Teachers
- Mark and manage attendance
- Toggle-based attendance interface

#### 👨‍💼 HOD
- Department dashboard
- View attendance and reports

---

### 🤖 AI Campus Assistant (Chatbot)

- Instant responses for:
  - Exam schedules
  - Fee structure
  - Academic calendar
- Voice recognition support (Web Speech API)
- Responsive on mobile and desktop

Example Queries:
- "When are mid exams?"
- "Show fee structure"
- "Academic calendar details"

---

## 🛠️ Technology Stack

### Frontend
- HTML5
- CSS3
- JavaScript (Vanilla)

### Additional Technologies
- Web Speech API (Voice Recognition)
- Responsive UI Design

---

## 📂 Project Structure

```
├── index.html
├── chatbot.js
├── dashboard_teacher.html
├── hod.html
├── 17-02-2026.ino   (Arduino Robot Code)
├── README.md
```

---

# 🔮 Future Enhancements

## 🤖 Robot
- GPS-based navigation
- Line following integration
- Bluetooth / WiFi control
- Camera-based object detection

## 💻 Web System
- Database integration (MySQL / Firebase)
- Authentication backend
- Deployment on cloud server
- Mobile application integration
- IoT integration with campus robot

---

# 📖 Conclusion

The JITS Smart Campus Automation System demonstrates the integration of:

- Embedded systems (Arduino Robotics)
- Autonomous navigation
- Web-based campus management
- AI-powered chatbot assistance

This project provides a complete smart campus solution combining hardware and software technologies.

---

## 👨‍💻 Author

Rudrarapu Sathvik  
CSE 
JITS College  

---

