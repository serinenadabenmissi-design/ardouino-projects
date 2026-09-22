# Arduino Projects

A collection of Arduino / ESP32 projects built while learning embedded systems and IoT — sensors, alarms, motor control, RFID access, and small "smart" systems (fire/gas detection, smart house, smart door).

> **Note:** These projects were built and tested on real hardware, but no photos or videos were taken at the time. Feel free to reproduce any of them from the code and wiring described below — pull requests with build photos are welcome!

## 🧰 Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (or PlatformIO)
- Arduino UNO/Nano and/or ESP32 board, depending on the project
- Libraries (install via Library Manager or copy from `libraries/`):
  - `DHT sensor library` (Adafruit) — temperature/humidity
  - `LiquidCrystal_I2C` — 16x2 I2C LCD screens
  - `MFRC522` — RFID reader/writer
  - `Servo` — servo motor control
  - `Wire` — I2C communication

## 📂 Projects

| Project | Description | Key components |
|---|---|---|
| `LCD` | Basic test displaying static text on a 16x2 I2C LCD | I2C LCD |
| `LCDdhtsensor` | Reads temperature & humidity from a DHT11 and shows it on the LCD | DHT11, I2C LCD |
| `project_led` | Sequential blinking of 3 LEDs | 3x LED |
| `project_button` | Turns an LED on/off using a push button | LED, push button |
| `res` | Simple digital input → LED output test | LED, digital sensor |
| `servo_motor` | Sweeps a servo motor back and forth | Servo motor |
| `robot_car` | Basic 4-wheel robot car motor control (forward/reverse, turning) | 4x DC motor, motor driver |
| `ventilo` | Automatic ventilation: reads temperature/humidity and switches a fan/relay + LCD display | DHT11, I2C LCD, relay, fan |
| `detectgaz` | Gas leak detection, prints sensor value to Serial Monitor | MQ gas sensor |
| `detectgazLCD` | Gas leak detection with LCD readout and buzzer alarm | MQ gas sensor, I2C LCD, buzzer, LEDs |
| `detectfire` | Flame detection with LED + buzzer alert | Flame sensor, buzzer, LEDs |
| `detectfireLCD` | Combined fire + gas detection with LCD display | Flame sensor, gas sensor, I2C LCD, buzzer |
| `detectgazfire` | Combined gas and fire detection with buzzer alert | Flame sensor, gas sensor, buzzer, LEDs |
| `protectfire` | Fire detection that also triggers a relay (e.g. cut power / activate pump) | Flame sensor, relay, buzzer, LEDs |
| `detecthumandtemp` | Reads and logs temperature/humidity data over Serial | DHT11 |
| `capdistance` | Distance measurement with buzzer/LED alert (obstacle detection) | Ultrasonic sensor (HC-SR04), buzzer, LEDs |
| `capdistanceLCD` | Same as above, with distance shown on LCD | Ultrasonic sensor (HC-SR04), I2C LCD, buzzer |
| `capwater` | Water level detection with LED indicators | Water level sensor, LEDs |
| `smart_house` | Mini smart home system: temperature/humidity, gas detection and distance sensing, all shown on LCD | DHT11, gas sensor, ultrasonic sensor, I2C LCD |
| `concour_smart_door` | Smart door system (built for a competition): RFID access + ultrasonic sensing + servo-controlled lock, with LCD feedback | RFID (MFRC522), ultrasonic sensor, servo, I2C LCD |
| `card-rfid` | Basic RFID card reader test (reads/prints card UID) | RFID (MFRC522) |
| `blue` | RFID-based access control with LCD feedback | RFID (MFRC522), I2C LCD |
| `LED-PHONE` / `ROBOT FIRE` | Fire-detecting robot car, remote-controllable | 4x DC motor, flame sensor, buzzer, relay |
| `intelligent_pen` | Motion-tracking "smart pen" using an IMU, streaming orientation data over I2C | ESP32, MPU6050 (accelerometer/gyroscope) |
| `I2C-scanner`, `test`, `test_esp` | Utility sketches to scan the I2C bus and find connected device addresses | ESP32, I2C devices |

## 📁 Repository structure

```
Arduino/
├── <project_name>/
│   └── <project_name>.ino
├── ...
└── libraries/          # Third-party libraries used across the projects
```

Each project lives in its own folder with a single `.ino` sketch, so you can open any folder directly in the Arduino IDE.

## 🚀 Getting started

1. Clone the repo:
   ```bash
   git clone https://github.com/serinenadabenmissi-design/ardouino-projects.git
   ```
2. Open the desired project folder's `.ino` file in the Arduino IDE.
3. Install any missing libraries listed above (or copy them from the `libraries/` folder into your Arduino `libraries` directory).
4. Wire up the components referenced in the sketch (pin numbers are defined at the top of each file).
5. Select your board and port, then upload.

## 👤 Author

**Benmissi Serine** — Full Stack Developer & AI Engineer
