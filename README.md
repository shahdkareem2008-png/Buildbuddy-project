# 🤖 BuildBuddy – Smart C++ Build Monitoring Robot

> **An interactive hardware-software integration system that monitors C++ compilation in real time and provides visual, audio, and physical feedback via an Arduino-controlled robot.**

**Category:** Embedded Systems & Software-Hardware Integration  

---

## 📋 Table of Contents
- [1. Project Overview](#-1-project-overview)
- [2. Project Objectives](#-2-project-objectives)
- [3. System Architecture](#-3-system-architecture)
- [4. Hardware Components & Pinout](#-4-hardware-components--pinout)
- [5. Software Technologies](#-5-software-technologies)
- [6. How It Works & Feedback System](#-6-how-it-works--feedback-system)
- [7. Installation & Setup](#-7-installation--setup)
- [8. Testing & Problem Solving](#-8-testing--problem-solving)
- [9. Team Members & Responsibilities](#-9-team-members--responsibilities)
- [10. Future Improvements](#-10-future-improvements)

---

## 📖 1. Project Overview
**BuildBuddy** bridges the gap between software development tools and physical hardware. It continuously monitors a C++ source file on a Windows machine; whenever the file is saved or modified, the application automatically runs a syntax check using the Visual C++ compiler and transmits the result to an **Arduino** board via **Serial Communication**. The robot instantly reacts by updating an **OLED screen**, rotating a **servo motor**, and playing distinct **buzzer tones**.

---

## 🎯 2. Project Objectives
* Automatically monitor changes in C++ source code in real time.
* Detect compilation and syntax-checking errors immediately upon saving.
* Establish reliable Serial Communication between a Windows PC and an Arduino board.
* Deliver clear visual, audio, and physical feedback to the developer.
* Demonstrate practical integration between desktop software and embedded systems.

---

## 🏗️ 3. System Architecture

### A. Computer Side (C++ Monitoring Application)
* Watches the target C++ source file using its `last-write` timestamp.
* Executes the Microsoft Visual C++ Compiler (`cl.exe`) in syntax-checking mode.
* Transmits a single-character status signal over the COM port (`9600 Baud`):

| Serial Signal | Build Status | Description |
| :---: | :--- | :--- |
| **`O`** | **Build Succeeded** | Syntax check passed without errors. |
| **`E`** | **Build Failed** | Compilation or syntax error detected. |

### B. Hardware Side (Arduino Robot)
* Listens for incoming serial signals (`O` or `E`).
* Drives the **OLED Display**, **Servo Motor**, and **Dual Buzzers** based on the received status.

---

## 🔌 4. Hardware Components & Pinout

### Components List

| Component | Function |
| :--- | :--- |
| **Arduino Board** | Main hardware microcontroller |
| **OLED Display (128×64)** | Displays real-time build status (`I2C Address: 0x3C`) |
| **Servo Motor** | Provides physical motion feedback |
| **Success Buzzer** | Emits audio feedback for successful builds |
| **Error Buzzer** | Emits warning tones for failed builds |
| **Jumper Wires** | Electrical connections |

### Pin Configuration

| Component | Arduino Pin |
| :--- | :--- |
| **Servo Motor** | `D9` |
| **Success Buzzer** | `D12` |
| **Error Buzzer** | `D11` |
| **OLED SDA** | `I2C SDA` (`A4` on Uno) |
| **OLED SCL** | `I2C SCL` (`A5` on Uno) |

---

## 💻 5. Software Technologies
* **Languages:** C++, Arduino C++
* **IDEs & Compilers:** Arduino IDE, Microsoft Visual Studio C++ Compiler (`cl.exe`)
* **APIs & Protocols:** Windows API, Serial Communication (`9600 Baud`)
* **Arduino Libraries:** `Adafruit_SSD1306`, `Adafruit_GFX`, `Servo`

---

## ⚙️ 6. How It Works & Feedback System

1. The C++ monitoring app starts and opens the configured serial port.
2. It continuously polls the target C++ source file for timestamp changes.
3. Upon saving a change, the app triggers `cl.exe` to validate syntax.
4. The result (`O` or `E`) is sent via Serial to the Arduino.
5. The robot responds immediately according to the table below:

| Build Result | Serial Signal | OLED Display Output | Servo Angle | Buzzer Feedback |
| :--- | :---: | :--- | :---: | :--- |
| **Success** | `O` | `OK – Build Succeeded` | `180°` | Two-tone confirmation sound |
| **Failure** | `E` | `ERROR – Build Failed` | `90°` | Three warning tones |

---

## 🚀 7. Installation & Setup

### Prerequisites
* Windows OS with **Microsoft Visual Studio C++ Build Tools** installed.
* **Arduino IDE** with the following libraries installed:
  * `Adafruit GFX Library`
  * `Adafruit SSD1306`
  * `Servo`

### Step 1 – Arduino Setup
1. Open the Arduino source file (`.ino`) in **Arduino IDE**.
2. Connect the Arduino board via USB and select the correct **Board** and **COM Port**.
3. Click **Upload** to flash the firmware.

### Step 2 – C++ Application Setup
1. Open the C++ monitoring project in **Visual Studio**.
2. Update the **monitored C++ file path**, the **Visual Studio compiler environment path**, and the **Arduino COM port** (e.g., `COM3`) to match your machine.
3. Build and run the application.

> ⚠️ **Important Note:** Make sure the **Arduino Serial Monitor is closed** before running the C++ monitoring application so the COM port is not blocked.

### Step 3 – Running BuildBuddy
1. Keep the Arduino connected to the PC.
2. Launch the C++ monitoring executable.
3. Edit and save your monitored C++ file (`Ctrl + S`) and watch BuildBuddy react!

---

## 🛠️ 8. Testing & Problem Solving
During testing, the system initially sent an error signal (`E`) even when the C++ source code had no errors. The team resolved this through the following engineering improvements:
* **Environment Initialization:** Properly initialized the Visual Studio compiler environment variables before invoking `cl.exe`.
* **Output Redirection:** Redirected compiler logs to a temporary file inside the application directory for accurate parsing.
* **Serial Synchronization:** Tuned serial port timing and buffer handling to prevent missed signals.
* **Power Management:** Detached the servo motor (`servo.detach()`) after reaching its target angle to reduce current draw and prevent OLED display flickering.

---

## 👥 9. Team Members & Responsibilities

### Team Members

| Student Name | Student ID |
| :--- | :--- |
| Samir Emad Samir | 26030047 |
| Sohila Hesham Mohamed | 26030089 |
| Seif Eldeen Mohamed Abdelhakeem | 26030410 |
| Shahd Kareem Said | 26030264 |

### Roles & Key Contributions

| Member | Role & Key Contributions |
| :--- | :--- |
| **Samer** | Designed overall system architecture, developed C++ file monitoring, implemented serial communication, and integrated hardware with software. |
| **Soheila** | Assembled physical robot components, designed the external appearance, and ensured mechanical compatibility. |
| **Seif** | Assembled the electronic circuit, verified wiring and electrical connections, and prepared the robot enclosure. |
| **Shahd** | Developed the Arduino firmware, designed the OLED display interface, and calibrated the servo motor and buzzers. |

---

## 🔮 10. Future Improvements
* Support for multiple C++ compilers (GCC, Clang) and cross-platform OS support.
* Wireless communication (Bluetooth / Wi-Fi via ESP32) between the PC and robot.
* Simultaneous monitoring of multi-file C++ projects.
* Richer desktop UI and additional hardware indicators (RGB LED strips).

---

## 🏁 Conclusion
**BuildBuddy** demonstrates how everyday software development workflows can be transformed into an interactive physical experience by combining C++, Windows APIs, Serial Communication, and Arduino robotics.

⸻
Project: BuildBuddy
Team: Group 9



