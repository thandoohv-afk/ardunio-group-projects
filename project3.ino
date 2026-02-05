#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22   // Use DHT22 sensor

#define BLUE_PIN   25
#define GREEN_PIN  26
#define YELLOW_PIN 27
#define RED_PIN    33   // Any free digital pin

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(BLUE_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);

  // Ensure all LEDs are OFF at startup
  digitalWrite(BLUE_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(RED_PIN, LOW);

  Serial.println("Temperature LED Project Ready (All LEDs OFF initially)");
}

void loop() {
  float temp = dht.readTemperature(); // Celsius

  if (isnan(temp)) {
    Serial.println("Failed to read temperature!");
    return;
  }

  // Turn off all LEDs first
  digitalWrite(BLUE_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(RED_PIN, LOW);

  String colorOn = ""; // Track which LED is ON

  // Temperature → LED mapping
  if (temp < 717) {
    digitalWrite(BLUE_PIN, HIGH);
    colorOn = "Blue";
  } 
  else if (temp >= 717 && temp < 750) {
    digitalWrite(GREEN_PIN, HIGH);
    colorOn = "Green";
  } 
  else if (temp >= 750 && temp <= 800) {
    digitalWrite(YELLOW_PIN, HIGH);
    colorOn = "Yellow";
  } 
  else {
    digitalWrite(RED_PIN, HIGH);
    colorOn = "Red";
  }

  // Print temperature and LED color
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" °C → LED ON: ");
  Serial.println(colorOn);

  delay(2000); // Update every 2 seconds
}
