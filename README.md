# Automatic Railway Gate (Arduino + Tinkercad)

An automatic railway level-crossing gate simulated in Tinkercad Circuits. An ultrasonic sensor detects an approaching train, a servo lowers the gate, and a buzzer and red LED warn road users. When the train has passed, the gate lifts and the green LED comes back on.

![Circuit](circuit.png)

## How it works

1. The HC-SR04 ultrasonic sensor measures distance continuously.
2. If an object comes closer than **50 cm**, the system treats it as an approaching train: the servo turns from 0° to 90° (gate down), the buzzer sounds and the red LED blinks with it.
3. When the object moves farther than **60 cm**, the gate lifts back to 0°, the buzzer stops, the red LED turns off and the green LED lights up.

The two different thresholds (50 cm to close, 60 cm to open) act as hysteresis, so the gate does not flutter when the object sits near the limit. The servo moves one degree at a time for a smooth, realistic motion. Distance readings and gate status are printed to the Serial Monitor.

## Components

| Component | Quantity |
|---|---|
| Arduino Uno R3 | 1 |
| HC-SR04 ultrasonic sensor (4-pin) | 1 |
| Micro servo (SG90) | 1 |
| Piezo buzzer | 1 |
| Red LED | 1 |
| Green LED | 1 |
| 220 Ω resistor | 2 |
| Breadboard | 1 |
| Jumper wires | as needed |

## Pin connections

| Component | Pin | Arduino |
|---|---|---|
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D10 |
| Servo | Signal | D6 |
| Servo | Power / Ground | 5V / GND |
| Buzzer | + | D8 |
| Buzzer | − | GND |
| Red LED | Anode (through 220 Ω) | D4 |
| Green LED | Anode (through 220 Ω) | D5 |
| LED cathodes | Short leg | GND |

![Schematic](schematic.png)

## How to run

1. Open the Tinkercad link above, or build the circuit from the table.
2. Click **Code**, switch to **Text**, and paste the contents of [`railway_gate.ino`](railway_gate.ino).
3. Click **Start Simulation** and open the **Serial Monitor**.
4. Drag the object in front of the ultrasonic sensor: closer than 50 cm closes the gate, farther than 60 cm opens it.

## Concepts used

- Ultrasonic distance measurement (trigger pulse and echo timing)
- PWM servo control with the `Servo` library
- Digital output control for LEDs and a buzzer
- Hysteresis thresholds to avoid false switching
- Serial debugging

## Future improvements

- Replace the ultrasonic sensor with IR sensors for real train detection on a track
- Add a second gate and a train-direction check
- Move to ESP32 and send gate status over WiFi to a dashboard
- Build the hardware version with a real Arduino

## Author

**ADD_YOUR_NAME**, B.Tech Electronics & Communication Engineering
