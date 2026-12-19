/*
  Automatic Railway Gate - Tinkercad Circuits
  Arduino Uno + HC-SR04 + SG90 servo + buzzer + red/green LEDs

  Pins:
    HC-SR04 TRIG -> D9
    HC-SR04 ECHO -> D10
    Servo signal -> D6
    Buzzer (+)   -> D8
    Red LED      -> D4 (through 220 ohm)
    Green LED    -> D5 (through 220 ohm)
*/

#include <Servo.h>

const int TRIG_PIN  = 9;
const int ECHO_PIN  = 10;
const int SERVO_PIN = 6;
const int BUZZER    = 8;
const int RED_LED   = 4;
const int GREEN_LED = 5;

const int CLOSE_CM = 50;   // train detected closer than this -> close gate
const int OPEN_CM  = 60;   // train gone beyond this -> open gate (hysteresis)

const int GATE_UP   = 0;   // servo angle, gate open
const int GATE_DOWN = 90;  // servo angle, gate closed

Servo gate;
bool gateClosed = false;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return 999;                   // nothing detected
  return duration * 0.034 / 2;                     // microseconds -> cm
}

void moveGate(int from, int to) {
  int step = (to > from) ? 1 : -1;
  for (int a = from; a != to; a += step) {
    gate.write(a);
    delay(15);                                     // smooth movement
  }
  gate.write(to);
}

void closeGate() {
  gateClosed = true;
  digitalWrite(GREEN_LED, LOW);
  moveGate(GATE_UP, GATE_DOWN);
  Serial.println("Train approaching: gate CLOSED");
}

void openGate() {
  gateClosed = false;
  noTone(BUZZER);
  digitalWrite(RED_LED, LOW);
  moveGate(GATE_DOWN, GATE_UP);
  digitalWrite(GREEN_LED, HIGH);
  Serial.println("Train passed: gate OPEN");
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  gate.attach(SERVO_PIN);
  gate.write(GATE_UP);
  digitalWrite(GREEN_LED, HIGH);

  Serial.begin(9600);
  Serial.println("Railway gate ready");
}

void loop() {
  float distance = readDistanceCm();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (!gateClosed && distance < CLOSE_CM) {
    closeGate();
  } else if (gateClosed && distance > OPEN_CM) {
    openGate();
  }

  if (gateClosed) {
    // warning: red LED and buzzer pulse together
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 1000);
    delay(200);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);
    delay(200);
  } else {
    delay(100);
  }
}
