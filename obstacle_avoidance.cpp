// Obstacle-avoidance sketch
// Stops, reverses, turns right when obstacle < 25cm
// Fail-safe: stops on invalid sensor reading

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