// Pin Definitions
const int trigPin = 5;      // HC-SR04 TRIG
const int echoPin = 18;     // HC-SR04 ECHO

const int greenLED = 12;
const int yellowLED = 14;
const int redLED = 27;

const int buzzer = 13;

// Distance thresholds (cm)
const int safeDist = 50;
const int warningDist = 20;

void setup() {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);
}

long getDistanceCM() {
  // Send 10µs pulse to trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo pulse duration
  long duration = pulseIn(echoPin, HIGH);

  // Convert to cm (speed of sound 343 m/s)
  long distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  long distance = getDistanceCM();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Reset LEDs and buzzer
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);
  noTone(buzzer);

  // Range checks
  if (distance > safeDist) {
    // Safe
    digitalWrite(greenLED, HIGH);
  } else if (distance > warningDist && distance <= safeDist) {
    // Warning
    digitalWrite(yellowLED, HIGH);
    tone(buzzer, 1000);      // Slow beep
    delay(300);
    noTone(buzzer);
    delay(300);
  } else if (distance <= warningDist) {
    // Danger
    digitalWrite(redLED, HIGH);
    tone(buzzer, 2000);      // Fast beep
    delay(100);
    noTone(buzzer);
    delay(100);
  }

  delay(100);  // Small delay for stability
}
