# 🔥 Fire Extinguishing Robot

An autonomous robot that detects and extinguishes fire using a flame sensor array, DC motor-driven chassis, servo-controlled water nozzle, and a mini water pump. Built on Arduino Uno.

---

## 📽️ Working Principle

1. Three flame sensors (left, center, right) continuously scan for IR radiation from fire.
2. The robot navigates toward the strongest fire source using differential drive logic.
3. Once within extinguishing range (center sensor reads very low), the motors stop.
4. A servo sweeps the water nozzle left-to-right while the pump is activated for ~3 seconds.
5. After extinguishing, the robot returns to idle/scan mode.

---

## 🧰 Components List

| Component | Specification | Qty |
|---|---|---|
| Arduino Uno | ATmega328P, 16 MHz | 1 |
| Flame Sensor Module | IR-based, analog output | 3 |
| L298N Motor Driver | Dual H-Bridge, 2A per channel | 1 |
| DC Gear Motors | 6V, 100–200 RPM | 2 |
| SG90 Micro Servo | 0–180°, 4.8–6V | 1 |
| Mini Submersible Pump | 3–6V DC | 1 |
| Relay Module (5V) | For pump control | 1 |
| Li-Po Battery | 7.4V 1500mAh | 1 |
| Robot Chassis (2WD) | With wheels + caster | 1 |
| Water Reservoir | Small container (~100ml) | 1 |
| Silicone Tubing | For water routing | 1 |
| Jumper Wires | Male-male / male-female | — |

---

## 🔌 Circuit Connections

### Flame Sensors → Arduino
| Sensor | Arduino Pin |
|---|---|
| Left Sensor (AO) | A0 |
| Center Sensor (AO) | A1 |
| Right Sensor (AO) | A2 |
| All VCC | 5V |
| All GND | GND |

### L298N Motor Driver → Arduino
| L298N Pin | Arduino Pin |
|---|---|
| ENA (Left PWM) | D5 |
| IN1 | D2 |
| IN2 | D3 |
| ENB (Right PWM) | D6 |
| IN3 | D7 |
| IN4 | D8 |
| 12V | Battery+ |
| GND | Battery– / Arduino GND |
| 5V out | Arduino 5V (optional) |

### Servo & Pump
| Component | Arduino Pin |
|---|---|
| Servo Signal | D10 |
| Pump Relay IN | D9 |
| Relay VCC | 5V |
| Relay GND | GND |

---

## 📐 Robot Layout

```
        [Flame L] [Flame C] [Flame R]
               ↓       ↓       ↓
          ┌─────────────────────┐
          │      Arduino Uno    │
          │   L298N Motor Driver│
          │─────────────────────│
   [Motor L]                [Motor R]
          │    [Servo + Nozzle] │
          │    [Water Pump]     │
          │    [Reservoir]      │
          └─────────────────────┘
                  [Caster]
```

---

## 💻 Software

- **IDE:** Arduino IDE 1.8+
- **Libraries:** `Servo.h` (built-in)
- **Language:** C++ (Arduino)

### Key Parameters (tunable in code)
```cpp
#define FIRE_THRESHOLD   400   // Lower = more sensitive
#define MOTOR_SPEED      180   // 0–255 forward speed
#define TURN_SPEED       140   // 0–255 turning speed
#define PUMP_ACTIVATION_MS 3000 // Pump on time in ms
```

---

## 🚀 How to Run

1. Wire components as per the circuit table above.
2. Open `fire_extinguishing_robot.ino` in Arduino IDE.
3. Select **Board:** Arduino Uno, **Port:** COMx / /dev/ttyUSBx.
4. Upload the sketch.
5. Power the robot via the Li-Po battery.
6. Place a small candle ~30–50 cm in front of the robot to test.

> ⚠️ Test in a safe environment. Keep water away from electronics. Use only small controlled flames for testing.

---

## 🔍 Sensor Calibration

Open Serial Monitor at **9600 baud** to observe live sensor readings. Adjust `FIRE_THRESHOLD` based on your sensor's ambient and fire readings. A candle at ~20 cm should read below 200 on the center sensor.

---

## 📁 File Structure

```
fire-extinguishing-robot/
├── fire_extinguishing_robot.ino   # Main Arduino sketch
└── README.md
```

---

## 🛠️ Future Improvements

- Add ultrasonic sensor for obstacle avoidance while navigating
- Implement PID-based motor control for smoother approach
- Use a larger pump and reservoir for real-world applicability
- Add buzzer/LED indicators for fire detection status

---

## 👤 Author

**OLipi Mohan Vamsi**  
Embedded Systems & Hardware Engineer  
[GitHub](https://github.com/OLipiMohanVamsi)
