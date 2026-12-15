# 🚲 Smart Bike Assistant – Arduino-Based Bike Safety System

An Arduino-based bike safety prototype designed to improve rider awareness through real-time speed monitoring, wet-road detection, obstacle detection, and automatic headlight control.

The system integrates multiple sensors with an Arduino Uno to monitor surrounding conditions and provide visual and audio warnings through an LCD display, LED, and buzzer.

---

## 📌 Project Overview

The **Smart Bike Assistant** is an embedded systems project developed using an Arduino Uno. It combines several sensing and warning mechanisms into one integrated bicycle safety prototype.

The system can:

- Measure bicycle wheel speed using an IR reflective sensor.
- Automatically control a headlight based on surrounding light conditions.
- Detect wet-road conditions using a rain detection circuit.
- Warn the rider when the road is wet and the detected speed exceeds a defined threshold.
- Detect obstacles in front of the bicycle.
- Activate a buzzer for warning conditions.
- Display real-time information and safety messages on a 16×2 LCD.

## ✨ Features

| Feature | Description |
|---|---|
| 🏎️ Speed Monitoring | Measures wheel speed using a TCRT5000 IR sensor. |
| 💡 Automatic Headlight | Uses an LDR to switch the white LED on in darkness. |
| 🌧️ Rain Detection | Identifies wet conditions using a rain sensor plate. |
| ⚠️ Wet-Road Warning | Displays a warning and activates the buzzer when wet-road conditions and the defined speed threshold occur together. |
| 🚧 Obstacle Detection | Detects nearby obstacles using an HC-SR04 ultrasonic sensor. |
| 🔊 Audio Alerts | Uses an active buzzer for safety warnings. |
| 📟 LCD Display | Displays speed and warning messages in real time. |

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno | Main microcontroller |
| TCRT5000 IR Sensor | Wheel movement and speed detection |
| HC-SR04 Ultrasonic Sensor | Obstacle detection |
| Rain Sensor Plate | Wet-road detection |
| LDR | Ambient light detection |
| White LED | Automatic headlight |
| Active Buzzer | Audio warning |
| 16×2 I2C LCD | Information display |
| 220Ω Resistor | LED current limiting |
| 10kΩ Resistors | Voltage-divider circuits |
| 9V Battery | Standalone power supply |
| Toy Bicycle Model | Physical project prototype |
| Jumper Wires | Circuit connections |

## 🔌 Pin Configuration

| Component | Arduino Pin |
|---|---|
| TCRT5000 Digital Output | D2 |
| White LED | D6 |
| Active Buzzer | D8 |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Rain Sensor Circuit | A0 |
| LDR Voltage Divider | A1 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Sensor Power | 5V |
| Common Ground | GND |

## ⚙️ How It Works

### 1. Speed Monitoring

The TCRT5000 IR reflective sensor detects a reflective mark attached to the bicycle wheel.

- Five detected pulses represent one complete wheel rotation.
- The Arduino measures the time taken for one rotation.
- Wheel circumference is calculated using the wheel diameter of 9 cm.
- Speed is calculated and displayed in kilometres per hour.

**Speed calculation:**

Wheel circumference:

`C = π × D`

`C = π × 0.09 ≈ 0.2827 m`

Speed:

`Speed (m/s) = Wheel Circumference / Rotation Time`

`Speed (km/h) = Speed (m/s) × 3.6`

An interrupt-based pulse-counting method is used to improve pulse detection.

### 2. Automatic Headlight Control

The LDR measures the surrounding light level.

- In darkness, the Arduino automatically switches ON the white LED.
- When sufficient light is detected, the LED switches OFF.
- Separate ON and OFF thresholds help prevent unnecessary switching.

### 3. Wet-Road Detection

The rain sensor plate detects the presence of water.

- The sensor circuit provides an analog reading to A0.
- The Arduino compares the reading with a defined threshold.
- When the reading exceeds the threshold, the road condition is identified as wet.

### 4. Wet-Road Speed Warning

When wet-road conditions are detected:

- The LCD displays `Road is Wet`.
- If the detected speed exceeds the defined demonstration threshold of 0.5 km/h, the LCD displays `Reduce Speed` and the buzzer activates.
- Otherwise, the LCD displays `Drive Safe`.

### 5. Obstacle Detection

The HC-SR04 ultrasonic sensor measures the distance to objects in front of the bicycle.

- The obstacle detection threshold is 15 cm.
- When an object is detected within this distance, the obstacle warning is activated.
- The LCD displays an obstacle warning and the buzzer sounds.

### 6. LCD Display and Audio Alerts

The 16×2 I2C LCD provides information about the current system condition.

Example messages:

| Condition | LCD Message |
|---|---|
| Normal operation | Speed: XX.X km/h |
| Wet road | Road is Wet / Drive Safe |
| Wet road + high speed | Road is Wet / Reduce Speed |
| Obstacle detected | Obstacle Detec / Be Carefull! |

The active buzzer provides an additional warning when an obstacle is detected or when the wet-road speed warning condition occurs.

## 🔧 Development Challenges and Improvements

During development, several hardware and software challenges were identified and resolved.

### Hall Effect Sensor Replacement

Initially, a Hall Effect sensor and neodymium magnet were selected for speed detection. However, testing produced inconsistent pulse readings and unreliable speed calculations.

The Hall Effect sensor was replaced with a TCRT5000 IR reflective sensor. A reflective mark was added to the wheel, and the system was calibrated to detect five pulses per complete rotation.

### Rain Sensor Circuit Modification

The initial rain sensor module did not provide useful analog readings during testing.

The rain plate was therefore connected directly using a voltage-divider circuit with a 10kΩ resistor, providing a usable analog signal for wet-road detection.

### LDR Feedback Problem

During integration, the headlight LED illuminated the LDR, causing unwanted switching.

This optical feedback issue was addressed by adjusting the physical positioning and shielding of the LDR.

### Speed Detection Improvement

Initial polling-based pulse detection missed some wheel pulses.

An interrupt-based pulse-counting method was introduced to improve detection reliability. Additional pulse filtering was implemented to reduce false readings.

## 💻 Software and Technologies

- **Programming Language:** Arduino C/C++
- **Microcontroller:** Arduino Uno
- **IDE:** Arduino IDE
- **Libraries:**
  - `Wire.h`
  - `LiquidCrystal_I2C.h`

## 🚀 Installation and Setup

1. Clone this repository:

   ```bash
   git clone https://github.com/TharaniBuddhima/SmartBikeAssistant-SaftySystem.git
   ```

2. Open the project folder.

3. Open the Arduino source code in Arduino IDE.

4. Install the required `LiquidCrystal_I2C` library through the Arduino IDE Library Manager.

5. Connect the components according to the pin configuration.

6. Connect the Arduino Uno to your computer using a USB cable.

7. Select the correct Arduino Uno board and COM port.

8. Upload the program.

9. Test the integrated system using the physical prototype.

**Power supply:** The completed prototype was tested using a 9V battery connected to the Arduino Uno barrel jack. The sensors and LCD receive regulated 5V from the Arduino.

## 🧪 Testing and Results

The integrated prototype was tested to verify its main functions.

| Test | Expected Result | Status |
|---|---|---|
| Wheel movement | Detect wheel pulses and calculate speed | ✅ Passed |
| Automatic headlight | LED switches according to light level | ✅ Passed |
| Rain detection | Identify wet and dry conditions | ✅ Passed |
| Wet-road warning | Display safety warning when required | ✅ Passed |
| Obstacle detection | Detect an object within 15 cm | ✅ Passed |
| Buzzer warning | Activate under warning conditions | ✅ Passed |
| LCD display | Display speed and warning messages | ✅ Passed |
| Integrated operation | Operate the connected features together | ✅ Passed |
| 9V battery test | Operate the standalone prototype | ✅ Passed |

### Final Prototype


![Smart Bike Assistant](images/full-prototype.png)

### Demonstration Video

https://youtu.be/MZOaV7fOAEQ

## ⚠️ Limitations

- This is an educational toy-bicycle prototype, not a certified bicycle safety device.
- The speed measurement depends on sensor alignment and wheel calibration.
- The rain detection circuit uses a threshold-based detection method.
- The obstacle detection range is limited by the ultrasonic sensor and its operating conditions.
- The speed threshold is configured for demonstration purposes and is not a real-world bicycle safety standard.
- The prototype does not include GPS, Wi-Fi, cloud connectivity, or a mobile application.

## 🔮 Future Improvements

- Add GPS-based location tracking.
- Introduce Bluetooth connectivity.
- Develop a companion mobile application.
- Add wireless emergency notifications.
- Improve sensor calibration and environmental reliability.
- Integrate rechargeable battery management.
- Design a weather-resistant enclosure for real-world testing.

## 🎯 Project Outcome

The Smart Bike Assistant was successfully developed, integrated, physically mounted, and tested using an Arduino Uno.

The completed prototype demonstrates how multiple sensors and embedded-system components can work together to monitor bicycle movement, identify environmental conditions, detect nearby obstacles, and provide automatic visual and audio warnings.

## 👩‍💻 Author

**Tharani Buddhima**

BSc in Information & Communication Technology (Physical Science)

**Areas of Interest:** Embedded Systems | Arduino | Cybersecurity | Hardware and Software Integration

GitHub: [TharaniBuddhima](https://github.com/TharaniBuddhima)

---

⭐ If you find this project interesting, consider giving the repository a star!

**Project Status: Completed** ✅
