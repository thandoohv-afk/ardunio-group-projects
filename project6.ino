#include "DHT.h"

// --- COMPONENT PINS ---
#define DHTPIN 4
#define DHTTYPE DHT11 




#define FAN_PIN 25           // PWM-controlled DC fan
#define PWM_CHANNEL 0
#define PWM_FREQ 25000
#define PWM_RESOLUTION 8

#define BLUE_PIN 26          // Comfort RGB LED pins
#define GREEN_PIN 27
#define RED_PIN 33

#define PIR_PIN 32           // Motion sensor
#define LDR_PIN 34           // Light sensor
#define LIGHT_PIN 2          // Light to turn on when dark + motion
#define LDR_THRESHOLD 2000   // Adjust based on your environment

DHT dht(DHTPIN, DHTTYPE);

// --- Timing ---
unsigned long lastUpdate = 0;
const unsigned long interval = 1000; // 1 second updates

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Fan PWM setup
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(FAN_PIN, PWM_CHANNEL);
  ledcWrite(PWM_CHANNEL, 0);

  // RGB LED setup
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);

  // Motion + Light
  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(LIGHT_PIN, LOW);

  Serial.println("Automated Room Comfort System Ready!");
}

void loop() {
  unsigned long now = millis();
  if (now - lastUpdate >= interval) {
    lastUpdate = now;

    // --- 1. Read Temperature & Humidity ---
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("Failed to read DHT11!");
      return;
    }

    // --- 2. Temperature → Fan & RGB LED ---
    int fanSpeed = 0;
    String comfortLevel = "";

    if (temp < 28) {
      fanSpeed = 0;
      comfortLevel = "Cool";
      digitalWrite(BLUE_PIN, HIGH);
      digitalWrite(GREEN_PIN, LOW);
      digitalWrite(RED_PIN, LOW);
    } 
    else if (temp >= 28 && temp <= 30) {
      fanSpeed = 128; // Medium speed
      comfortLevel = "Comfortable";
      digitalWrite(BLUE_PIN, LOW);
      digitalWrite(GREEN_PIN, HIGH);
      digitalWrite(RED_PIN, LOW);
    } 
    else {
      fanSpeed = 255; // High speed
      comfortLevel = "Hot";
      digitalWrite(BLUE_PIN, LOW);
      digitalWrite(GREEN_PIN, LOW);
      digitalWrite(RED_PIN, HIGH);
    }

    ledcWrite(PWM_CHANNEL, fanSpeed);

    // --- 3. Motion + LDR Light Control (AND logic) ---
    int ldrValue = analogRead(LDR_PIN);
    int motionDetected = digitalRead(PIR_PIN);
    bool lightOn = (ldrValue < LDR_THRESHOLD) && (motionDetected == HIGH);
    digitalWrite(LIGHT_PIN, lightOn ? HIGH : LOW);

    // --- 4. Serial Output ---
    Serial.print("Temperature: "); Serial.print(temp); Serial.print(" °C, ");
    Serial.print("Humidity: "); Serial.print(hum); Serial.print("%, ");
    Serial.print("Fan: "); Serial.print(fanSpeed); Serial.print(" → "); Serial.print(comfortLevel); Serial.print(", ");
    Serial.print("LDR: "); Serial.print(ldrValue); Serial.print(", ");
    Serial.print("Motion: "); Serial.print(motionDetected ? "YES" : "NO"); Serial.print(", ");
  }
}
