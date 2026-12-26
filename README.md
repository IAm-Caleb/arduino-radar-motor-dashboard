# Arduino Ultrasonic Radar & DC Motor Controller

A multi-function embedded system built on the **Arduino Uno** combining a 180° sweeping ultrasonic radar, real-time 16×2 LCD telemetry dashboard, IR remote control, visual/audible obstacle alerts, and an L293D-driven DC motor.

**[Run Live Simulation on Wokwi](https://wokwi.com/projects/484429739009716225)**

## Hardware Demo Videos
* **[Watch Full Hardware Demo Video 1](https://youtu.be/lsUSpz43ozc)**
* **[Watch Full Hardware Demo Video 2](https://youtu.be/5SAWPrU96S8)**

## Physical Hardware Build
![Physical Build 1](physical_picture_1.jpeg)
![Physical Build 2](physical_picture_2.jpeg)

## Wokwi Simulation Screenshots
![Wokwi Simulation 1](wokwi_simulation_1.png)
![Wokwi Simulation 2](wokwi_simulation_2.png)
![Wokwi Simulation 3](wokwi_simulation_3.png)
![Wokwi Simulation 4](wokwi_simulation_4.png)

## Features
* **180° Ultrasonic Radar:** Sweeps an HC-SR04 sensor on a servo motor to detect obstacles within `10 cm`.
* **Obstacle Alerts:** Pauses the sweep when an object is detected, blinking the Red LED and pulsing the buzzer in sync—beep rate speeds up as the obstacle gets closer.
* **Real-Time LCD Dashboard:** Displays system status (`SYSTEM READY`, `SCANNING: SAFE`, `OBSTACLE DETECT!`) and live telemetry (`D` = motor state, `S` = sweep state, `U` = distance in cm).
* **IR Remote Control:** Power toggle, radar sweep toggle, DC motor ON/OFF, and motor direction reversal.
* **Non-Blocking Architecture:** Uses `millis()` and `micros()` state machines (plus Timer2 assignment for `IRremote`) so the servo, ultrasonic sensor, buzzer, LCD, and IR receiver run smoothly without blocking each other.

## Hardware Components
* Arduino Uno
* 16×2 LCD Display (parallel mode)
* HC-SR04 Ultrasonic Sensor
* Micro Servo Motor (SG90)
* IR Receiver & IR Remote (Elegoo)
* L293D Motor Driver IC & DC Motor (with fan blade)
* Buzzer (Active in hardware; passive with software 1 kHz pulse in Wokwi)
* Green & Red LEDs + 220Ω Resistors
* Breadboard & Jumper Wires

## Pin Mapping (Identical for Both Builds)

| Component | Pin |
| :--- | :--- |
| **LCD (RS, E, D4, D5, D6, D7)** | `12, 9, 4, 6, 7, 8` |
| **IR Receiver (DAT)** | `11` |
| **Servo Motor (PWM)** | `10` |
| **L293D Motor Driver (EN1, IN1, IN2)** | `5, 2, 3` |
| **HC-SR04 (ECHO, TRIG)** | `A0, A1` |
| **Buzzer** | `A2` |
| **Green LED / Red LED** | `A3 / A4` |

## IR Remote Controls

| Button | Physical Remote (Elegoo) | Wokwi Virtual Remote | Function |
| :--- | :--- | :--- | :--- |
| **Power** | `69` | `162` | Master System ON / OFF |
| **Play** | `64` | `168` | Start / Stop radar sweep |
| **0** | `22` | `104` | DC Motor ON / OFF |
| **Repeat / Return** | `13` | `176` | Reverse DC motor direction |

## Two Code Versions: Physical Hardware vs. Wokwi Simulation
Because Wokwi's virtual components behave differently than the physical hardware on the breadboard, this repository includes separate sketches for each setup:

* **Wokwi Simulation Code ([`sketch.ino`](sketch.ino) + custom chips):**
  * Uses custom Wokwi chips ([`l293d.chip.c`](l293d.chip.c), [`l293d.chip.json`](l293d.chip.json), [`dc-motor.chip.c`](dc-motor.chip.c), [`dc-motor.chip.json`](dc-motor.chip.json)) to simulate the L293D driver and DC motor logic, logging direction (`CW` / `CCW` / `STOPPED`) to the Serial Monitor.
  * Uses a non-blocking `micros()` 1 kHz square wave to drive Wokwi's passive buzzer without conflicting with `IRremote` on Timer2.
* **Physical Hardware Code ([`radar_system_real_life_code.ino`](radar_system_real_life_code.ino)):**
  * Drives a real L293D IC and DC motor powered by an external supply sharing a common `GND` with the Arduino Uno.
  * Uses simple `digitalWrite()` calls to drive the physical active buzzer.
  * Mapped to the physical Elegoo IR remote command codes shown above.

## How to Run
* **In Browser (No Hardware):** Open the [Wokwi Simulation link](https://wokwi.com/projects/484429739009716225), hit **Play**, press **Power** then **Play** on the virtual remote, and slide the HC-SR04 below `10 cm`.
* **On Physical Hardware:** Wire the components using the pin table above, install the `IRremote`, `Servo`, and `LiquidCrystal` libraries in the Arduino IDE, and upload [`radar_system_real_life_code.ino`](radar_system_real_life_code.ino) to your Arduino Uno.

## Libraries Used
* `IRremote`
* `Servo`
* `LiquidCrystal`
