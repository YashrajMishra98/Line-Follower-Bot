// IR Pins
const int leftIR = A0;
const int centerIR = A1;
const int rightIR = A2;

// Motor Driver
const int enA = 3;
const int in1 = 2;
const int in2 = 4;

const int enB = 6;
const int in3 = 5;
const int in4 = 7;

// Base speed
int baseSpeed = 120;

// PID Constants
float Kp = 25;
float Ki = 0;
float Kd = 15;

float error = 0;
float previousError = 0;
float integral = 0;

void setup() {

  pinMode(leftIR, INPUT);
  pinMode(centerIR, INPUT);
  pinMode(rightIR, INPUT);

  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  Serial.begin(9600);

  forward();
}

void loop() {

  int L = digitalRead(leftIR);
  int C = digitalRead(centerIR);
  int R = digitalRead(rightIR);

  // Calculate Error

  if (L == 0 && C == 1 && R == 1)
    error = -2;

  else if (L == 0 && C == 0 && R == 1)
    error = -1;

  else if (L == 1 && C == 0 && R == 1)
    error = 0;

  else if (L == 1 && C == 0 && R == 0)
    error = 1;

  else if (L == 1 && C == 1 && R == 0)
    error = 2;

  // Line Lost
  else if (L == 1 && C == 1 && R == 1) {

    if (previousError < 0)
      error = -3;
    else
      error = 3;
  }

  // Junction or wide line
  else if (L == 0 && C == 0 && R == 0) {
    error = 0;
  }

  // PID

  integral += error;

  float derivative = error - previousError;

  float correction =
      Kp * error +
      Ki * integral +
      Kd * derivative;

  previousError = error;

  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;

  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  setMotorSpeed(leftSpeed, rightSpeed);

  delay(10);
}

void forward() {

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void setMotorSpeed(int leftSpeed, int rightSpeed) {

  forward();

  analogWrite(enA, leftSpeed);
  analogWrite(enB, rightSpeed);
}
