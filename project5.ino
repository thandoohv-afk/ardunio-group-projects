#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT11   // 🔹 CHANGED to DHT11

#define FAN_PIN 25   // PWM pin controlling transistor/MOSFET

// ESP32 PWM settings
#define PWM_CHANNEL 0
#define PWM_FREQ 25000     // 25 kHz
#define PWM_RESOLUTION 8  // 0–255

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Setup PWM
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(FAN_PIN, PWM_CHANNEL);
  ledcWrite(PWM_CHANNEL, 0);   // Fan OFF at start

  Serial.println("Temperature-based Fan Control Ready (DHT11)");
}

void loop() {
  float temp = dht.readTemperature(); // Using your temperature logic

  if (isnan(temp)) {
    Serial.println("Failed to read temperature!");
    return;
  }

  int fanSpeed = 0;
  String fanState = "OFF";

  // 🔴 Temperature logic LEFT UNCHANGED
  if (temp < 25) {
    fanSpeed = 0;
    fanState = "OFF";
  }
  else if (temp >= 25 && temp < 30) {
    fanSpeed = 80;      // LOW speed
    fanState = "LOW";
  }
  else if (temp >= 30 && temp < 35) {
    fanSpeed = 150;     // MEDIUM speed
    fanState = "MEDIUM";
  }
  else {
    fanSpeed = 255;     // HIGH speed
    fanState = "HIGH";
  }

  // Apply PWM
  ledcWrite(PWM_CHANNEL, fanSpeed);

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" → Fan: ");
  Serial.println(fanState);

  delay(1000);
}
