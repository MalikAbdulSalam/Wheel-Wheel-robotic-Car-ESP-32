// Motor-only test sketch
// Repeats: forward 2s, stop 1s, backward 2s, stop 1s,
//          left 2s, stop 1s, right 2s, stop 3s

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