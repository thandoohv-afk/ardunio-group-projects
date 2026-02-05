#include "DHT.h"

// Pins
#define SOIL_PIN     34
#define DHT_PIN      4
#define BLUE_LED     26
#define GREEN_LED    27
#define RED_LED      33
#define YELLOW_LED   32
#define BUZZER       25

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// PWM settings
const int pwmFreq = 5000;
const int pwmResolution = 8;
const int blueChannel = 0;
const int greenChannel = 1;
const int redChannel = 2;
const int yellowChannel = 3;

// Calibration
#define SOIL_DRY  300
#define SOIL_WET  700
#define TEMP_MIN 18
#define TEMP_MAX 28

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Setup PWM channels
  ledcSetup(blueChannel, pwmFreq, pwmResolution);
  ledcSetup(greenChannel, pwmFreq, pwmResolution);
  ledcSetup(redChannel, pwmFreq, pwmResolution);
  ledcSetup(yellowChannel, pwmFreq, pwmResolution);

  ledcAttachPin(BLUE_LED, blueChannel);
  ledcAttachPin(GREEN_LED, greenChannel);
  ledcAttachPin(RED_LED, redChannel);
  ledcAttachPin(YELLOW_LED, yellowChannel);

  pinMode(BUZZER, OUTPUT);
}

void loop() {
  int soilVal = analogRead(SOIL_PIN);
  int moisturePercent = map(soilVal, SOIL_DRY, SOIL_WET, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  float temp = dht.readTemperature();

  // --- Map moisture to LEDs ---
  int redBrightness   = map(constrain(30 - moisturePercent, 0, 30), 0, 30, 0, 255);   // Dry
  int greenBrightness = map(constrain(moisturePercent - 30, 0, 40), 0, 40, 0, 255);   // Optimal
  int blueBrightness  = map(constrain(moisturePercent - 70, 0, 30), 0, 30, 0, 255);   // Wet

  // --- Temperature scaling for yellow ---
  int yellowBrightness = 0;
  if (temp < TEMP_MIN) yellowBrightness = map(TEMP_MIN - temp, 0, TEMP_MIN, 0, 255);
  else if (temp > TEMP_MAX) yellowBrightness = map(temp - TEMP_MAX, 0, TEMP_MAX, 0, 255);

  // Apply PWM
  ledcWrite(redChannel, redBrightness);
  ledcWrite(greenChannel, greenBrightness);
  ledcWrite(blueChannel, blueBrightness);
  ledcWrite(yellowChannel, yellowBrightness);

  // Optional buzzer for extreme dry 
  if (moisturePercent < 20) {
    tone(BUZZER, 1000, 300);
  }

  // --- Serial Output ---
  Serial.print("Soil: "); Serial.print(moisturePercent); Serial.print("%\t");
  Serial.print("Temp: "); Serial.print(temp); Serial.print("°C\t");
  Serial.println("PWM LED levels: R " + String(redBrightness) + " G " + String(greenBrightness) + 
                 " B " + String(blueBrightness) + " Y " + String(yellowBrightness));

  delay(2000);
}
