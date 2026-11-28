void setup() {
  pinMode(10, OUTPUT);
  pinMode(9, INPUT_PULLUP);   // button between pin 2 and GND
}

void loop() {
  if (digitalRead(9) == LOW) {   // pressed
    digitalWrite(10, HIGH);
  } else {
    digitalWrite(10, LOW);
  }
}
