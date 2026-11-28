// Pins
#define moisturepin A0
#define pump 7
#define ledWet 8   // green LED: moisture present, pump OFF
#define ledDry 9   // red LED: soil dry, pump ON

// Settings
const int dryThreshold = 300;               // <= 300 means dry soil
const unsigned long wetBlinkMs = 500;       // slow blink when wet
const unsigned long dryBlinkMs = 200;       // fast blink when dry

int moisturevalue = 0;
int lastmoisturevalue = -1;

unsigned long lastToggle = 0;
bool ledState = false;

void setup()
{
  Serial.begin(9600);
  pinMode(pump, OUTPUT);
  pinMode(ledWet, OUTPUT);
  pinMode(ledDry, OUTPUT);
  pinMode(moisturepin, INPUT);
}

void loop()
{
  moisturevalue = analogRead(moisturepin);
  bool dry = (moisturevalue <= dryThreshold);

  // Pump control (runs every loop)
  digitalWrite(pump, dry ? HIGH : LOW);

  // Print only when the reading changes
  if (moisturevalue != lastmoisturevalue) {
    lastmoisturevalue = moisturevalue;
    Serial.println("Soil moisture value = " + String(moisturevalue) +
                   (dry ? " - Pump ON" : " - Pump OFF"));
  }

  // Non-blocking blink timer (faster when dry)
  unsigned long interval = dry ? dryBlinkMs : wetBlinkMs;
  if (millis() - lastToggle >= interval) {
    lastToggle = millis();
    ledState = !ledState;
  }

  // Only the LED matching the current state blinks; the other stays off
  digitalWrite(ledDry, dry && ledState);
  digitalWrite(ledWet, !dry && ledState);

  delay(20);
}
