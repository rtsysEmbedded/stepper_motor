# 28BYJ-48 + ULN2003 + ESP32

Control a 28BYJ-48 stepper motor using an ESP32 and ULN2003 driver board.

## Hardware

* ESP32
* 28BYJ-48
* ULN2003
* External 5V power supply (recommended)

---

# Wiring

## ULN2003 → ESP32

| ULN2003 | ESP32  |
| ------- | ------ |
| IN1     | GPIO14 |
| IN2     | GPIO27 |
| IN3     | GPIO26 |
| IN4     | GPIO25 |
| GND     | GND    |
| VCC     | 5V     |

## Motor → ULN2003

Connect the 5-pin motor connector directly to the ULN2003 board.

---

# Important Notes

## 1. Common Ground

ESP32 GND and ULN2003 GND must be connected together.

Without a shared ground:

* motor vibration
* unstable movement
* ESP32 resets

can occur.

---

## 2. External Power Supply

The ESP32 5V pin often cannot provide enough current for the motor.

Recommended:

* external 5V supply for ULN2003 VCC
* connect power supply GND to ESP32 GND

---

## 3. Correct Stepper Sequence

Many 28BYJ-48 motors vibrate because the phase order is incorrect.

Typical working sequence:

```cpp id="u5u2zr"
Stepper myStepper(2048, 14, 26, 27, 25);
```

instead of:

```cpp id="r9l1tr"
Stepper myStepper(2048, 14, 27, 26, 25);
```

The middle phases are often swapped.

---

# Arduino Code

## Using Stepper Library

```cpp id="03k4nt"
#include <Stepper.h>

const int stepsPerRevolution = 2048;

Stepper myStepper(
  stepsPerRevolution,
  14,
  26,
  27,
  25
);

void setup() {

  Serial.begin(115200);

  myStepper.setSpeed(10);
}

void loop() {

  myStepper.step(512);

  delay(1000);

  myStepper.step(-512);

  delay(1000);
}
```

---

# Installing Libraries

Arduino IDE:

* Sketch
* Include Library
* Manage Libraries

Install:

* `Stepper`

or recommended:

* AccelStepper

---

# Troubleshooting

## Motor Only Vibrates

Possible causes:

* wrong phase sequence
* insufficient power
* missing common ground

Try different pin orders:

```cpp id="7sqjlwm"
Stepper(2048, 14, 26, 27, 25)
Stepper(2048, 14, 27, 26, 25)
Stepper(2048, 14, 25, 27, 26)
```

---

## LEDs Blink But No Rotation

The coil order is incorrect.

Swap the middle two phases.

---

## ESP32 Resets

Power supply current is insufficient.

Use external 5V power.

---

# How It Works

The ULN2003 energizes the stepper motor coils in sequence:

```text id="2j6k9g"
A → B → C → D
```

If the order is incorrect, the magnetic field oscillates and the motor vibrates instead of rotating.

---

# License

MIT License
