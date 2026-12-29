/*
 * Info:
 * LED1 (White)  for LDR:         ledLDR
 * LED2 (Green)  for Temperature: ledTEMP
 * LED3 (Blue)   for Rain:        ledRAIN
 * (LED3 is NOT included in Tinkercad as capacitive sensor is unavailable)
 * LED4 (Yellow) for Movement:    ledMOVE
 */

#include <LiquidCrystal.h>
// #include <CapacitiveSensor.h>

// LED1: Darkness (LDR)
const int analogLDR = A1; // Analog input for LDR
const int ledLDR = 4;     // LED for darkness
int sensorvalue = 0;

// LED2: Temperature (TMP36 & LCD)
LiquidCrystal lcd(2, 3, 10, 11, 12, 13);
const int ledTEMP = 5;    // LED for temperature
const int temp36 = A0;    // Analog input for TMP36

/*
// LED3: Rain detector
CapacitiveSensor capSensor = CapacitiveSensor(0, 1); // Capacitive sensor pins
int threshold = 70;
const int ledRAIN = 6;    // LED for rain
*/

// LED4: Movement (Ultrasonic & Piezo)
const int trigPin = 9;
const int echoPin = 8;
const int ledMOVE = 7;
const int piezo = A2;     // Piezo buzzer

void setup() {
  Serial.begin(9600);

  // LED1
  pinMode(ledLDR, OUTPUT);

  // LED2
  lcd.begin(16, 2);
  pinMode(ledTEMP, OUTPUT);

  /*
  // LED3
  pinMode(ledRAIN, OUTPUT);
  */

  // LED4
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledMOVE, OUTPUT);
  pinMode(piezo, OUTPUT);
}

void loop() {
  // ---------------- LED1: Darkness ----------------
  sensorvalue = analogRead(analogLDR);
  if (sensorvalue < 550) {
    Serial.print("LDR has sensed that it is NIGHT, the value is ");
    Serial.print(sensorvalue);
    Serial.println("...Good evening Sir/ Madam!");
    digitalWrite(ledLDR, HIGH); // LED on
  } else {
    Serial.print("LDR has sensed that it is MORNING, the value is ");
    Serial.print(sensorvalue);
    Serial.println("...Good morning Sir/ Madam!");
    digitalWrite(ledLDR, LOW);  // LED off
  }

  // ---------------- LED2: Temperature ----------------
  int sensorVal = analogRead(temp36);
  float voltage = (sensorVal / 1024.0) * 5.0;
  float temperature = (voltage - 0.5) * 100.0;

  // Print on LCD
  lcd.setCursor(0, 0);
  lcd.print("Degree C = ");
  lcd.print(temperature);

  // Print on Serial Monitor and blink LED
  if (temperature > 35) {
    Serial.print("Temperature is HIGH; degree is ");
    Serial.print(temperature);
    Serial.println("...Oh my! It's so hot!");
    digitalWrite(ledTEMP, HIGH); // LED on
    delay(500);                  // Wait for 0.5 seconds
    digitalWrite(ledTEMP, LOW);  // LED off
    delay(500);                  // Wait for 0.5 seconds
  } else if (temperature < 16) {
    Serial.print("Temperature is LOW; degree is ");
    Serial.print(temperature);
    Serial.println("...Brrrr....It's cold!");
    digitalWrite(ledTEMP, HIGH); // LED on
    delay(2000);                 // Wait for 2 seconds
    digitalWrite(ledTEMP, LOW);  // LED off
    delay(2000);                 // Wait for 2 seconds
  } else {
    Serial.print("Temperature is NORMAL; Degree is ");
    Serial.print(temperature);
    Serial.println("...Love the cooling weather!");
    digitalWrite(ledTEMP, HIGH); // LED on
    delay(1000);                 // Wait for 1 second
    digitalWrite(ledTEMP, LOW);  // LED off
    delay(1000);                 // Wait for 1 second
  }

  /*
  // ---------------- LED3: Rain Detector ----------------
  long sensorValue = capSensor.capacitiveSensor(30);
  Serial.println(sensorValue);

  if (sensorValue > threshold) {
    digitalWrite(ledRAIN, HIGH);
    Serial.println("Capacitive sensor has sensed light rain...Remember to keep the laundry!");
  } else {
    digitalWrite(ledRAIN, LOW);
    Serial.println("Capacitive sensor knows that it's still sunny!");
  }
  delay(10);
  */

  // ---------------- LED4: Movement ----------------
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration / 2) / 29.1;

  if (distance < 35) {
    digitalWrite(ledMOVE, HIGH);
    delay(1000);
    digitalWrite(ledMOVE, LOW);
    digitalWrite(piezo, HIGH);

    Serial.print("Ultrasonic sensor has DETECTED TARGET within ");
    Serial.print(distance);
    Serial.println("cm range...Careful, might be a stranger!");
    Serial.println("   ");
  } else {
    digitalWrite(ledMOVE, LOW);
    digitalWrite(piezo, LOW);

    Serial.print("Ultrasonic sensor has DETECTED NO TARGET within ");
    Serial.print(distance);
    Serial.println("cm range...You're safe from any stranger danger!");
    Serial.println("   ");
  }

  delay(1000);
}
