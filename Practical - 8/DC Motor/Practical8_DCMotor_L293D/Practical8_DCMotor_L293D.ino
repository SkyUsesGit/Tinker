/*
  Practical 8 (DC motor part) - DC motor control using L293D and Arduino UNO

  L293D connections:
    pin 1  (EN1,2) -> D9   (PWM = speed)
    pin 2  (IN1)   -> D8   (direction)
    pin 7  (IN2)   -> D7   (direction)
    pin 3  (OUT1)  -> motor terminal 1
    pin 6  (OUT2)  -> motor terminal 2
    pin 16 (VCC1)  -> 5V   (logic supply)
    pin 8  (VCC2)  -> motor supply (+9V battery)
    pins 4,5,12,13 -> GND  (common with Arduino GND and battery -)
    pins 9,10,15   -> GND  (second channel unused)

  Direction:  IN1=HIGH, IN2=LOW  -> forward
              IN1=LOW,  IN2=HIGH -> reverse
              IN1=IN2            -> motor stops
  Speed:      analogWrite(EN, 0..255) sets the PWM duty cycle on the enable pin.
*/

const int EN_PIN  = 9;   // must be a PWM pin (3, 5, 6, 9, 10, 11 on the UNO)
const int IN1_PIN = 8;
const int IN2_PIN = 7;

void forward(int speed) {
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(EN_PIN, speed);
}

void reverse(int speed) {
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, HIGH);
  analogWrite(EN_PIN, speed);
}

void stopMotor() {
  analogWrite(EN_PIN, 0);
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
}

void setup() {
  pinMode(EN_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  Serial.begin(9600);
  stopMotor();
  Serial.println("DC motor with L293D started");
}

void loop() {
  Serial.println("Forward - increasing speed");
  for (int speed = 51; speed <= 255; speed += 51) {
    forward(speed);
    Serial.print("PWM value: ");
    Serial.println(speed);
    delay(1000);
  }

  Serial.println("Stop");
  stopMotor();
  delay(1500);

  Serial.println("Reverse - increasing speed");
  for (int speed = 51; speed <= 255; speed += 51) {
    reverse(speed);
    Serial.print("PWM value: ");
    Serial.println(speed);
    delay(1000);
  }

  Serial.println("Stop");
  stopMotor();
  delay(1500);
}
