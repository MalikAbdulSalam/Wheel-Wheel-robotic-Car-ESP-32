# ESP32-S3-CAM 4-Wheel Obstacle-Avoidance Robot

A practical guide for an ESP32-S3-CAM, L298N dual H-bridge driver, four 3.7V DC motors and an HC-SR04 ultrasonic distance sensor.

> **⚠️ Read before wiring:** ESP32-S3-CAM boards are not all pin-compatible. The GPIO numbers in this guide are only a **proposed example**, not a guaranteed pinout for your board. Check the exact board's pinout/schematic and make sure the selected GPIOs are not used by the camera, PSRAM, flash, USB, SD card or onboard peripherals. Do not connect anything to a GPIO until this is verified.

---

## 1. Parts required

- ESP32-S3-CAM board with camera
- L298N dual H-bridge motor driver
- Four 3.7V-rated DC motors and four-wheel chassis
- HC-SR04 ultrasonic sensor
- Motor battery/power source suitable for the motors and their stall current
- Separate regulated 5V supply for the L298N logic (if using external logic power) and a suitable supply for the ESP32-S3-CAM
- One 1kΩ resistor and one 2kΩ resistor for the HC-SR04 ECHO voltage divider
- Jumper wires, switch, and suitable battery wiring

## 2. Understand the motor grouping

The L298N controls two motor channels. Connect the two left-side motors in parallel to channel A, and the two right-side motors in parallel to channel B.

| L298N output | Connect to |
|---|---|
| OUT1 and OUT2 | Left-front and left-rear motors in parallel |
| OUT3 and OUT4 | Right-front and right-rear motors in parallel |

If one motor in a pair turns opposite to the other, reverse the two wires on that motor. Confirm that the combined stall current of each pair is within the L298N's real thermal/current capability. Many small L298N modules overheat with high-current motors.

## 3. L298N power wiring

> **⚠️ Important correction:** The L298N is not a 3.7V regulator. Its motor supply input (often marked `12V`, `Vs` or `+12V`) is the motor supply input, not a requirement to use a 12V battery. The L298N has a substantial voltage drop, so it is often a poor choice for 3.7V motors: the motors may run weakly or not start. Do not use 7V or 12V merely to make the board's LED illuminate; that can overvoltage the motors. Use a motor driver designed for low-voltage motors if the L298N cannot provide adequate motor voltage.

### Logic supply and 5V-EN jumper

- **5V-EN jumper installed:** the module's onboard 5V regulator is enabled. The motor-supply input must be within the regulator's specified input range (check the exact module documentation; many modules expect a higher motor-supply voltage). Do not feed another external 5V source into the 5V pin at the same time.
- **5V-EN jumper removed:** supply a clean, regulated 5V to the L298N `5V` logic terminal. Connect the regulator ground to L298N GND. This is the usual choice when using a separate regulated logic supply.

| Terminal | Connection |
|---|---|
| L298N `Vs / 12V / +12V` | Positive of the correctly selected motor supply; voltage must suit the motors and driver. Do not assume it should be 12V. |
| L298N `GND` | Motor battery negative and common ground. |
| L298N `5V` | Only when 5V-EN is removed: regulated 5V logic supply positive. Leave unconnected when using the onboard regulator. |
| ESP32-S3-CAM GND | Common ground with L298N and sensor. |

Power the ESP32-S3-CAM from its USB-C programming/power port or a clean supply exactly as specified for your board. Do not power the ESP32 from the L298N 5V terminal. All systems need a common ground for the control signals to work, but do not connect the positive rails of separate supplies together unless the power design specifically calls for it.

## 4. Example signal wiring

The following is the example pin assignment used in the sketches below. Verify every pin against your exact ESP32-S3-CAM board before use.

| ESP32-S3-CAM example GPIO | Connect to |
|---|---|
| GPIO 1 | L298N IN1 |
| GPIO 2 | L298N IN2 |
| GPIO 42 | L298N IN3 |
| GPIO 41 | L298N IN4 |
| GPIO 21 | HC-SR04 TRIG |
| GPIO 47 | HC-SR04 ECHO through voltage divider |
| GND | L298N GND and HC-SR04 GND |

Keep the L298N ENA and ENB jumpers installed for full-speed operation, if your board has those jumpers. With them installed, the code controls direction only, not speed.

## 5. HC-SR04 wiring and 5V ECHO protection

| HC-SR04 pin | Connection |
|---|---|
| VCC | Regulated 5V |
| GND | Common GND |
| TRIG | Example GPIO 21 |
| ECHO | Example GPIO 47 through the divider below |

```
HC-SR04 ECHO ----[ 1kΩ ]----+---- ESP32 GPIO 47
                            |
                          [ 2kΩ ]
                            |
                           GND

HC-SR04 VCC --------------- regulated 5V
HC-SR04 GND --------------- common GND
HC-SR04 TRIG -------------- ESP32 GPIO 21
```

> **🚨 Do not connect HC-SR04 ECHO directly to an ESP32 pin.** The sensor's ECHO output can be 5V, while ESP32 GPIOs are not 5V tolerant. Use the resistor divider or a suitable level shifter.

## 6. USB-C programming with Arduino IDE

1. Use a USB-C data cable, not a charge-only cable. Connect the board directly to the computer.
2. Install Arduino IDE.
3. Open **File → Preferences**. Add this Boards Manager URL if it is not already present:  
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
4. Open **Tools → Board → Boards Manager**, search for `esp32`, and install **esp32 by Espressif Systems**.
5. Select the board profile recommended by the board maker. If no exact profile exists, `ESP32S3 Dev Module` may be a starting point, but flash size, PSRAM and USB settings must match the board.
6. Select the COM/serial port that appears when the board is connected.
7. If upload does not start, hold BOOT, tap RESET, release BOOT, then retry upload. Board button labels and procedure can vary.

*Do not guess flash size or PSRAM settings. Check the product listing, silkscreen, module marking or board schematic.*

## 7. Motor-only test sketch

Use this first to check the motors. Keep the wheels lifted off the floor. This sketch repeats: forward 2s, stop 1s, backward 2s, stop 1s, left 2s, stop 1s, right 2s, stop 3s. It does not use the ultrasonic sensor.

```cpp
#define IN1 1
#define IN2 2
#define IN3 42
#define IN4 41

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopCar();
}

void loop() {
  forward();
  delay(2000);

  stopCar();
  delay(1000);

  backward();
  delay(2000);

  stopCar();
  delay(1000);

  turnLeft();
  delay(2000);

  stopCar();
  delay(1000);

  turnRight();
  delay(2000);

  stopCar();
  delay(3000);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
```

## 8. Obstacle-avoidance sketch

After the motor-only test works and the GPIO pinout has been verified, this sketch reads the HC-SR04. If an obstacle is within 25cm, the robot stops, reverses briefly, turns right, then checks again. It uses a fail-safe response: if the sensor times out or gives an invalid reading, the robot stops rather than assuming the path is clear.

```cpp
// Verify these GPIOs against your exact ESP32-S3-CAM pinout.
#define IN1 1
#define IN2 2
#define IN3 42
#define IN4 41

#define TRIG 21
#define ECHO 47

const int OBSTACLE_CM = 25;

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  digitalWrite(TRIG, LOW);
  stopCar();
  delay(500);
}

void loop() {
  int distance = getDistanceCm();

  Serial.print("Distance: ");
  Serial.println(distance);

  // 0 means timeout/invalid reading: stop safely.
  if (distance == 0) {
    stopCar();
    delay(150);
    return;
  }

  if (distance > OBSTACLE_CM) {
    forward();
  } else {
    stopCar();
    delay(250);

    backward();
    delay(350);

    stopCar();
    delay(200);

    turnRight();
    delay(450);

    stopCar();
    delay(200);
  }

  delay(60);
}

int getDistanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long duration = pulseIn(ECHO, HIGH, 30000UL);

  if (duration == 0) {
    return 0;
  }

  int cm = (int)(duration * 0.0343f / 2.0f);

  // Reject readings outside a practical HC-SR04 range.
  if (cm < 2 || cm > 400) {
    return 0;
  }

  return cm;
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
```

> **⚠️ Turning behavior:** This code turns right for a fixed time; it does not look left and right to compare paths. If the robot turns the wrong way or spins instead of turning, swap the wires of the affected motor pair or reverse that side's direction logic. A more capable version can use a servo-mounted ultrasonic sensor to scan both sides.

## 9. Test procedure

1. With power disconnected, check all wiring and ensure there are no loose strands or short circuits.
2. Raise the chassis so all four wheels are clear of the ground.
3. Power the ESP32 and motor driver using their correctly rated supplies with a common ground.
4. Upload the motor-only test. Confirm that each side moves in the intended direction.
5. If a motor on one side spins backwards relative to its partner, reverse that motor's two output wires.
6. Test the HC-SR04 separately using the Serial Monitor at 115200 baud. Check that distances change when you move an object in front of the sensor.
7. Upload the obstacle-avoidance sketch and test with a large, soft obstacle in an open area.
8. Monitor the L298N and battery temperature. Stop if the driver, wiring or battery becomes hot, or if motors stall.

## 10. Troubleshooting

| Problem | Things to check |
|---|---|
| ESP32 does not appear on the computer | Try a known USB data cable, another USB port, and the board's BOOT/RESET download procedure. Check whether the board requires a USB driver. |
| Upload fails | Confirm board profile, COM port, USB mode, flash/PSRAM settings and download mode. |
| Only one side moves | Check the L298N channel wiring, ENA/ENB jumpers, motor supply and common ground. |
| Motors turn opposite ways | Reverse the two wires of the motor or motor pair that is reversed. |
| Motors are weak or do not start | The L298N voltage drop may be too large for 3.7V motors. Check battery voltage under load and motor stall current; consider a low-voltage, higher-efficiency driver. |
| Distance always reads zero | Check sensor 5V and GND, TRIG/ECHO wiring, divider resistors, GPIO selection and sensor orientation. |
| ESP32 resets when motors start | Use appropriately rated separate supplies, common ground, short/thick motor wires, and suitable supply decoupling. Do not power motors from the ESP32. |

## 11. Important final checks

- ESP32 GPIOs are 3.3V logic and are not 5V tolerant.
- Never feed the HC-SR04's 5V ECHO directly into an ESP32 GPIO.
- Do not connect a motor battery to the ESP32 3.3V pin.
- Do not connect two power-source positive outputs together unless the design explicitly supports it.
- Check the actual motor stall current and the L298N module's thermal limits; four motors can exceed its practical capability.
- Confirm the exact ESP32-S3-CAM pinout before using the example GPIO numbers.

---

**Board-specific note:** This is a general build guide. To make the wiring truly exact, identify the ESP32-S3-CAM manufacturer/model and verify its pinout, camera connections, flash/PSRAM configuration and USB implementation.
