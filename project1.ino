// ESP32 LDR-controlled LED (real-time)

#define LED_PIN 2        // Built-in LED
#define LDR_PIN 34       // Analog input
#define THRESHOLD 4000   // Adjust this value after testing

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("ESP32 STARTED");
  Serial.println("LDR controlling LED...");
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);  // 0–4095

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // Dark → LED ON, Bright → LED OFF
  if (ldrValue < THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  delay(50); // very small delay only to stabilize serial output
}
