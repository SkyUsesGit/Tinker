/*
  Practical 9 - Smart Street Light System (Arduino UNO + LDR)

  Wiring (voltage divider, LDR on the 5V side):
      5V --- LDR ---+--- 10k ohm --- GND
                    |
                    +--> A0
  The Tinkercad photoresistor has only 2 legs and no polarity, so it can be
  fitted either way round: one leg to 5V, the other leg to A0 and the 10k resistor.
  Street lights (3 LEDs, each with its own 220 ohm resistor to GND):
      D9, D10, D11

  Reading is HIGH in bright light and LOW in the dark.
  Lights switch ON  when the reading falls below THRESHOLD_ON.
  Lights switch OFF when the reading rises above THRESHOLD_OFF.
  The gap between the two thresholds (hysteresis) stops flickering at dusk.
*/

const int LDR_PIN = A0;
const int LED_PINS[] = {9, 10, 11};
const int NUM_LEDS = 3;

const int THRESHOLD_ON  = 350;   // dark   -> lights ON  (tune with the Serial Monitor)
const int THRESHOLD_OFF = 450;   // bright -> lights OFF (must be higher than THRESHOLD_ON)
const int SAMPLES = 10;          // readings averaged to reduce noise

bool lightsOn = false;

int readLight() {
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogRead(LDR_PIN);
    delay(5);
  }
  return sum / SAMPLES;
}

void setLights(bool on) {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], on ? HIGH : LOW);
  }
  lightsOn = on;
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
  setLights(false);
  Serial.println("Smart Street Light started");
}

void loop() {
  int level = readLight();

  if (!lightsOn && level < THRESHOLD_ON) {
    setLights(true);
  } else if (lightsOn && level > THRESHOLD_OFF) {
    setLights(false);
  }

  Serial.print("LDR reading: ");
  Serial.print(level);
  Serial.print("  |  Street lights: ");
  Serial.println(lightsOn ? "ON" : "OFF");

  delay(500);
}
