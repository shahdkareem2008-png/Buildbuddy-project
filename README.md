BuildBuddy – Smart C++ Build Monitoring Robot

Group 9
Student Name	Student ID
Samir Emad Samir	26030047
Sohila Hesham Mohamed	26030089
Seif Eldeen Mohamed Abdelhakeem	26030410
Shahd Kareem Said	26030264

1. Project Overview

BuildBuddy is a smart hardware-software integration project designed to monitor C++ code compilation on a Windows computer and provide real-time visual, audio, and physical feedback through an Arduino-controlled robot.

The system connects a C++ monitoring application to an Arduino board using Serial Communication. Whenever the monitored C++ source file is modified, the application checks its compilation status and sends a corresponding signal to the Arduino.

The robot then responds by displaying the build status on an OLED screen, moving a servo motor, and activating a buzzer.

2. Project Objectives

* Monitor changes in C++ source code automatically.
* Detect compilation or syntax-checking errors.
* Establish communication between a computer and Arduino.
* Display build results in real time.
* Provide visual, audio, and physical feedback.
* Demonstrate practical integration between software and hardware.

3. System Architecture

BuildBuddy consists of two main components:

A. Computer Side – C++ Application

The C++ application is responsible for:

* Monitoring a specified C++ source file.
* Detecting file modifications using its last-write timestamp.
* Running the Microsoft Visual C++ Compiler (cl.exe) in syntax-checking mode.
* Identifying whether the compilation check succeeds or fails.
* Sending the appropriate signal to Arduino through the serial port.

Communication Signals:

Signal	Meaning
O	Build Succeeded
E	Build Failed

B. Hardware Side – Arduino

The Arduino receives serial signals and controls the robot’s components.

Hardware Responses:

* OLED Display: Shows the current build status.
* Servo Motor: Moves to a predefined angle depending on the result.
* Buzzer: Produces different sounds for successful and failed checks.

4. Hardware Components

Component	Function
Arduino Board	Main hardware controller
OLED Display (128×64)	Displays build status
Servo Motor	Provides physical feedback
Success Buzzer	Indicates successful checks
Error Buzzer	Indicates failed checks
Connecting Wires	Electrical connections

Pin Configuration

Component	Arduino Pin
Servo Motor	D9
Success Buzzer	D12
Error Buzzer	D11
OLED SDA	I2C SDA
OLED SCL	I2C SCL

OLED I2C address: 0x3C

Serial communication speed: 9600 Baud

5. Software Technologies

* C++
* Arduino C++
* Arduino IDE
* Microsoft Visual Studio C++ Compiler
* Windows API
* Serial Communication
* Adafruit SSD1306 Library
* Adafruit GFX Library
* Servo Library

6. How the System Works

1. The C++ monitoring application starts and opens the configured serial port.
2. It continuously checks the monitored source file for modifications.
3. When a change is detected, the application runs the compiler’s syntax check.
4. The application determines the result:
    * O for a successful check.
    * E for a failed check.
5. The signal is transmitted to Arduino through serial communication.
6. Arduino updates the OLED display, moves the servo, and activates the corresponding buzzer.

7. Arduino Feedback System

Successful Check

* OLED displays: OK – Build Succeeded
* Servo moves to 180 degrees.
* Success buzzer plays a two-tone sound.

Failed Check

* OLED displays: ERROR – Build Failed
* Servo moves to 90 degrees.
* Error buzzer plays three warning tones.

8. Testing and Problem Solving

During testing, the team encountered an issue where the system sent an error signal (E) even when the C++ code was correct.

The issue was addressed by improving the background validation process and synchronizing compiler-check results with serial communication status.

Additional improvements included:

* Initializing the Visual Studio compiler environment before running the compiler.
* Redirecting compiler output to a temporary file in the application directory.
* Improving serial communication configuration.
* Detaching the servo after movement to help reduce unnecessary power consumption and prevent OLED display interruptions.

9. Installation and Usage

Requirements

* Windows operating system.
* Arduino board connected to the computer.
* Microsoft Visual Studio C++ Build Tools.
* Arduino IDE.
* Required Arduino libraries:
    * Adafruit GFX Library.
    * Adafruit SSD1306.
    * Servo Library.

Step 1 – Arduino Setup

1. Open the Arduino IDE.
2. Install the required libraries.
3. Open the Arduino source file.
4. Connect the Arduino board.
5. Select the correct board and COM port.
6. Upload the code.

Step 2 – C++ Application Setup

1. Open the C++ source file in Visual Studio.
2. Configure the monitored C++ file path.
3. Configure the correct Arduino COM port.
4. Make sure the Visual Studio compiler environment path is correct.
5. Build and run the monitoring application.

Important: The provided C++ code contains machine-specific paths and a configured COM3 port. These values must be updated according to the computer’s configuration before running the application.

Step 3 – Run BuildBuddy

1. Connect the Arduino to the computer.
2. Close the Arduino Serial Monitor.
3. Run the C++ monitoring application.
4. Modify and save the monitored C++ file.
5. Observe the robot’s response to the compilation check.

10. Team Members and Responsibilities

Samer

* Designed the overall system architecture.
* Developed C++ file monitoring.
* Implemented serial communication.
* Integrated hardware and software components.

Soheila

* Assembled the physical components.
* Designed the robot’s external appearance.
* Ensured component compatibility with the robot structure.

Seif

* Assembled the electronic circuit.
* Verified wiring and electrical connections.
* Prepared the robot enclosure.

Shahd

* Developed the Arduino program.
* Designed the OLED display interface.
* Calibrated the servo motor and buzzer.

11. Future Improvements

* Support for multiple compiler configurations.
* Wireless communication between the computer and robot.
* Enhanced monitoring for multiple C++ source files.
* Improved user interface and system feedback.
* Additional hardware indicators and notifications.

12. Conclusion

BuildBuddy demonstrates how software development tools can be integrated with embedded systems to create an interactive code-monitoring solution.

By combining C++, Arduino, serial communication, and hardware feedback components, the project provides an innovative way to visualize compilation results and improve the interaction between programmers and their development environments.

⸻
Project: BuildBuddy
Team: Group 9



