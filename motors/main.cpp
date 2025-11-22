#include <Arduino.h>

// Define pin numbers
const int pot1Pin = A0;
const int pot2Pin = A1;
const int outputPin1 = 7;
const int outputPin2 = 8;

// Variables to store delay times
unsigned long delayTime1;
unsigned long delayTime2;

void setup() {
  Serial.begin(9600);
  pinMode(outputPin1, OUTPUT);
  pinMode(outputPin2, OUTPUT);
  
  // Read potentiometers and calculate delay times
  delayTime1 = map(analogRead(pot1Pin), 0, 1023, 1000, 120000);
  delayTime2 = map(analogRead(pot2Pin), 0, 1023, 1000, 120000);

  Serial.print("Delay 1: ");
  Serial.println(delayTime1);
  Serial.print("Delay 2: ");
  Serial.println(delayTime2);

  Serial.println("Turning first motor on...");
  digitalWrite(outputPin1, HIGH);
  delay(delayTime1);
  Serial.println("Turning first motor off...");
  digitalWrite(outputPin1, LOW);

  // Control second output pin
  Serial.println("Turning second motor on...");
  digitalWrite(outputPin2, HIGH);
  delay(delayTime2);
  Serial.println("Turning second motor off...");
  digitalWrite(outputPin2, LOW);

}

void loop() {
  digitalWrite(outputPin1, LOW);
  digitalWrite(outputPin2, LOW);
  delay(500);
}