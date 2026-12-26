#define IR_USE_AVR_TIMER2  // Stops IRremote from fighting Servo.h over Timer1
#include <IRremote.hpp>
#include <Servo.h>
#include <LiquidCrystal.h>

int servopin = 10;
Servo myservo;

int rs = 12;
int en = 9;
int d4 = 4;
int d5 = 6;
int d6 = 7;
int d7 = 8;
LiquidCrystal mylcd(rs, en, d4, d5, d6, d7);

int IRpin = 11;
int speedpin = 5;
int dir1 = 2;
int dir2 = 3;
int speed = 255;

String button;
unsigned long lastIRTime = 0;

int DcMotorState = 0;     // 0 = OFF, 1 = Dir 1, 2 = Dir 2
int DcPreviousState = 1;
int LCDState = 0;

int servoSweep = 0;       // 0 = OFF, 1 = ON
int servoAngle = 180;
int servoStep = 3;
unsigned long lastServoTime = 0;
int servointerval = 15;   // Smooth & fast sweep

int echopin = A0;
int trigpin = A1;
unsigned long lastUltraTime = 0;
unsigned long echoStart = 0;
int echoState = 0;        // 0 = idle, 1 = waiting HIGH, 2 = measuring HIGH
int distance = 0;
int stopDistance = 10;    // Stop servo & beep if object is 10 cm or closer

int buzzerPin = A2;
int greenLedPin = A3;
int redLedPin = A4;
unsigned long lastBeepTime = 0;
int buzzerState = LOW;
int beepInterval = 0;

// Non-blocking software tone variables (avoids Timer2 clash with IRremote)
unsigned long lastToneToggle = 0;
int tonePinState = LOW;

unsigned long lastLCDTime = 0;

void updateLCD() {
  // --- Row 0: System / Radar Status (16 chars) ---
  mylcd.setCursor(0, 0);
  if (servoSweep == 0) {
    mylcd.print("  SYSTEM READY  ");
  } else if (distance == 0 || distance > stopDistance) {
    mylcd.print(" SCANNING: SAFE ");
  } else {
    mylcd.print("OBSTACLE DETECT!");
  }

  // --- Row 1: Telemetry "D:0 S:0 U:120cm " (max 16 chars) ---
  mylcd.setCursor(0, 1);
  mylcd.print("D:");
  mylcd.print(DcMotorState); // 0 = off, 1 = Dir 1, 2 = Dir 2
  mylcd.print(" S:");
  mylcd.print(servoSweep);   // 0 = off, 1 = sweeping
  mylcd.print(" U:");

  if (servoSweep == 1) {
    mylcd.print(distance);
    mylcd.print("cm   ");
  } else {
    mylcd.print("--   ");
  }
}

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IRpin);

  pinMode(speedpin, OUTPUT);
  pinMode(dir1, OUTPUT);
  pinMode(dir2, OUTPUT);
  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);

  digitalWrite(dir2, LOW);
  digitalWrite(dir1, LOW);
  analogWrite(speedpin, 0);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(greenLedPin, LOW);
  digitalWrite(redLedPin, LOW);

  DcMotorState = 0;
  DcPreviousState = 1;
  LCDState = 0;

  mylcd.begin(16, 2);
  mylcd.noDisplay();
  Serial.println("LCD is OFF!!!");

  myservo.attach(servopin);
  myservo.write(servoAngle);
  delay(500);
}

void loop() {
  button = "";

  // Non-blocking IR read with 200 ms debounce cooldown
  if (IrReceiver.decode()) {
    if (millis() - lastIRTime >= 200) {
      lastIRTime = millis();
      Serial.print("IR Command: ");
      Serial.println(IrReceiver.decodedIRData.command);
      // Assignments
      if (IrReceiver.decodedIRData.command == 162) { button = "Power"; }
      else if (IrReceiver.decodedIRData.command == 70) { button = "V+"; }
      else if (IrReceiver.decodedIRData.command == 71) { button = "Stop"; }
      else if (IrReceiver.decodedIRData.command == 68) { button = "Rewind"; }
      else if (IrReceiver.decodedIRData.command == 168) { button = "Play"; }
      else if (IrReceiver.decodedIRData.command == 67) { button = "FF"; }
      else if (IrReceiver.decodedIRData.command == 7)  { button = "Down"; }
      else if (IrReceiver.decodedIRData.command == 21) { button = "V-"; }
      else if (IrReceiver.decodedIRData.command == 9)  { button = "Up"; }
      else if (IrReceiver.decodedIRData.command == 104) { button = "0"; }
      else if (IrReceiver.decodedIRData.command == 25) { button = "Eq"; }
      else if (IrReceiver.decodedIRData.command == 176) { button = "Repeat"; }
      else if (IrReceiver.decodedIRData.command == 12) { button = "1"; }
      else if (IrReceiver.decodedIRData.command == 24) { button = "2"; }
      else if (IrReceiver.decodedIRData.command == 94) { button = "3"; }
      else if (IrReceiver.decodedIRData.command == 8)  { button = "4"; }
      else if (IrReceiver.decodedIRData.command == 28) { button = "5"; }
      else if (IrReceiver.decodedIRData.command == 90) { button = "6"; }
      else if (IrReceiver.decodedIRData.command == 66) { button = "7"; }
      else if (IrReceiver.decodedIRData.command == 82) { button = "8"; }
      else if (IrReceiver.decodedIRData.command == 74) { button = "9"; }
    }
    IrReceiver.resume();
  }

  // LCD & Master Power Control
  if (button == "Power") {
    if (LCDState == 0) {
      mylcd.display();
      mylcd.clear();
      LCDState = 1;
      Serial.println("System ON");
      updateLCD();
    } else {
      mylcd.noDisplay();
      mylcd.clear();
      LCDState = 0;
      Serial.println("LCD is OFF!!!");

      // Turn off DC motor & remember last direction
      digitalWrite(dir1, LOW);
      digitalWrite(dir2, LOW);
      analogWrite(speedpin, 0);
      if (DcMotorState != 0) {
        DcPreviousState = DcMotorState;
      }
      DcMotorState = 0;

      // Stop servo sweep, silence buzzer, turn off LEDs & reset ultrasonic state
      servoSweep = 0;
      echoState = 0;
      distance = 0;
      buzzerState = LOW;
      tonePinState = LOW;
      digitalWrite(buzzerPin, LOW);
      digitalWrite(greenLedPin, LOW);
      digitalWrite(redLedPin, LOW);
    }
  }

  if (LCDState == 1) {
    // Servo Sweep Toggle (Play button)
    if (button == "Play") {
      if (servoSweep == 0) {
        servoSweep = 1;
        Serial.println("Servo Sweep ON");
      } else {
        servoSweep = 0;
        echoState = 0;
        distance = 0;
        buzzerState = LOW;
        tonePinState = LOW;
        digitalWrite(buzzerPin, LOW);
        digitalWrite(greenLedPin, LOW);
        digitalWrite(redLedPin, LOW);
        Serial.println("Servo Sweep OFF");
      }
      updateLCD();
    }

    // Non-blocking Servo Sweep + Ultrasonic Reading + Buzzer + LEDs (ONLY when servoSweep is ON)
    if (servoSweep == 1) {
      if (distance == 0 || distance > stopDistance) {
        if (millis() - lastServoTime >= servointerval) {
          lastServoTime = millis();
          servoAngle = servoAngle + servoStep;

          if (servoAngle >= 180) {
            servoAngle = 180;
            servoStep = -servoStep;
          } else if (servoAngle <= 0) {
            servoAngle = 0;
            servoStep = -servoStep;
          }
          myservo.write(servoAngle);
        }

        // Safe -> Green LED ON, Red LED & Buzzer OFF
        buzzerState = LOW;
        tonePinState = LOW;
        digitalWrite(buzzerPin, LOW);
        digitalWrite(redLedPin, LOW);
        digitalWrite(greenLedPin, HIGH);
      } else {
        // Obstacle detected (1 cm to stopDistance) -> Green OFF, Red & Buzzer blink/beep in sync
        beepInterval = map(distance, 1, stopDistance, 60, 400);
        beepInterval = constrain(beepInterval, 60, 400);

        digitalWrite(greenLedPin, LOW);

        if (millis() - lastBeepTime >= beepInterval) {
          lastBeepTime = millis();
          buzzerState = !buzzerState;
          digitalWrite(redLedPin, buzzerState);
        }

        // Software 1000 Hz square wave for Wokwi passive buzzer
        if (buzzerState == HIGH) {
          if (micros() - lastToneToggle >= 500) {
            lastToneToggle = micros();
            tonePinState = !tonePinState;
            digitalWrite(buzzerPin, tonePinState);
          }
        } else {
          digitalWrite(buzzerPin, LOW);
          tonePinState = LOW;
        }
      }

      // 1. Trigger ultrasonic sensor every 100 ms when idle
      if (echoState == 0 && millis() - lastUltraTime >= 100) {
        lastUltraTime = millis();
        digitalWrite(trigpin, LOW);
        delayMicroseconds(2);
        digitalWrite(trigpin, HIGH);
        delayMicroseconds(10);
        digitalWrite(trigpin, LOW);
        echoState = 1;
      }

      // 2. Wait for ECHO to go HIGH
      if (echoState == 1) {
        if (digitalRead(echopin) == HIGH) {
          echoStart = micros();
          echoState = 2;
        } else if (millis() - lastUltraTime > 20) {
          distance = 0;
          Serial.println("0 cm");
          echoState = 0;
        }
      }

      // 3. Wait for ECHO to go LOW, compute, and print distance
      if (echoState == 2) {
        if (digitalRead(echopin) == LOW) {
          unsigned long ultratime = micros() - echoStart;
          distance = (ultratime * 0.0343) / 2.0;

          Serial.print(distance);
          Serial.println(" cm");
          echoState = 0;
        } else if (micros() - echoStart > 25000) {
          distance = 0;
          Serial.println("0 cm");
          echoState = 0;
        }
      }
    }

    // DC Motor ON/OFF Control (0 button)
    if (button == "0") {
      if (DcMotorState != 0) {
        digitalWrite(dir2, LOW);
        digitalWrite(dir1, LOW);
        analogWrite(speedpin, 0);
        DcPreviousState = DcMotorState;
        DcMotorState = 0;
        Serial.println("DC Motor is OFF!!!");
      } else {
        if (DcPreviousState == 1) {
          digitalWrite(dir1, LOW);
          digitalWrite(dir2, HIGH);
          analogWrite(speedpin, speed);
          DcMotorState = 1;
          Serial.println("DC Motor is ON, Direction 1");
        } else if (DcPreviousState == 2) {
          digitalWrite(dir1, HIGH);
          digitalWrite(dir2, LOW);
          analogWrite(speedpin, speed);
          DcMotorState = 2;
          Serial.println("DC Motor is ON, Direction 2");
        }
      }
      updateLCD();
    }

    // Change DC Motor Direction (Repeat button)
    if (button == "Repeat") {
      if (DcMotorState != 0) {
        if (DcMotorState == 1) {
          digitalWrite(dir1, HIGH);
          digitalWrite(dir2, LOW);
          analogWrite(speedpin, speed);
          DcMotorState = 2;
          Serial.println("DC Motor is ON, Direction 2");
        } else if (DcMotorState == 2) {
          digitalWrite(dir1, LOW);
          digitalWrite(dir2, HIGH);
          analogWrite(speedpin, speed);
          DcMotorState = 1;
          Serial.println("DC Motor is ON, Direction 1");
        }
        updateLCD();
      }
    }

    // Refresh LCD every 150 ms while sweeping (smooth, no flicker)
    if (servoSweep == 1 && millis() - lastLCDTime >= 150) {
      lastLCDTime = millis();
      updateLCD();
    }
  }
}