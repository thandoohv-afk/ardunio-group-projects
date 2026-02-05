#include <ESP32Servo.h>

#define POT_PIN 34       // Analog pin connected to potentiometer
#define SERVO_PIN 27     // PWM pin connected to servo

Servo myServo;          // Create a servo object

void setup() {
  Serial.begin(115200);

  myServo.attach(SERVO_PIN);   // Attach the servo to the pin
  Serial.println("Servo Control with Potentiometer Ready");
}

void loop() {
  // Read potentiometer (0-4095 for ESP32 ADC)
  int potValue = analogRead(POT_PIN);

  // Map potentiometer value to servo angle (0-180)
  int angle = map(potValue, 0, 4095, 0, 180);

  // Move servo to mapped angle
  myServo.write(angle);

  // Print values to Serial Monitor
  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print(" → Servo Angle: ");
  Serial.println(angle);

  delay(150); // Small delay for smooth motion
}