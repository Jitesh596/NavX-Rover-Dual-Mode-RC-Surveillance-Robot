# NavX Rover : Dual Mode RC Surveillance Robot 🚗🤖

NavX Rover is an Arduino-based smart surveillance robot designed to work in two different modes: **Manual Mode** and **Autonomous Mode**. The project combines wireless Bluetooth control with obstacle avoidance for smart navigation.

## Features

- Bluetooth-based manual control using smartphone
- Autonomous obstacle detection and avoidance
- Servo-based ultrasonic sensor scanning
- Forward, backward, left, right movement control
- Smart path decision-making
- Dual operational mode switching

## Working Principle

### Manual Mode
The robot is controlled wirelessly using a smartphone through Bluetooth. Commands are sent to the Arduino, which controls the motors through the motor driver.

Commands:
- F → Forward
- B → Backward
- L → Left
- R → Right
- S → Stop

### Autonomous Mode
In autonomous mode, the ultrasonic sensor detects obstacles. The sensor is mounted on a servo motor that rotates left and right to scan surroundings. The Arduino compares distances and selects the safer path.

## Components Used

- Arduino UNO
- L298N Motor Driver
- HC-05 Bluetooth Module
- HC-SR04 Ultrasonic Sensor
- SG90 Servo Motor
- DC Motors
- Robot Chassis
- Wheels
- Battery Pack
- Jumper Wires

## Circuit Connections

- Bluetooth TX → Arduino RX
- Bluetooth RX → Arduino TX
- Motor Driver IN Pins → Arduino Digital Pins
- Ultrasonic Trigger/Echo → Arduino Pins
- Servo Signal → Arduino PWM Pin

## Technologies Used

- Arduino IDE
- Embedded C/C++
- Bluetooth Communication
- Sensor Integration
- Motor Control Logic

## Applications

- Smart Surveillance
- Obstacle Avoidance Robot
- Security Monitoring
- Educational Robotics
- Autonomous Navigation

## Future Improvements

- Live Camera Integration
- GPS Tracking
- Wi-Fi Based Control
- Voice Commands
- AI-based Navigation

## Team Members

- Jiya Sinha  
- Yash Kaushik  
- Pragyan Nanda  
- Punit  
- Jitesh Kumar  
- Abhinav Kashyap  
- Priyansh  

## Mentor

Gaurav

## Project Status

Completed ✅

---
Maker Lab Project | NavX Rover
