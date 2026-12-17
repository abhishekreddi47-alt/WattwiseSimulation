
/*
  WATTWISE - Industrial Energy Monitoring System
  ESP32 + 3 Potentiometers + 3 Slide Switches + Red LED
*/

#include <Arduino.h>

// Potentiometer pins
const int motorPot = 34;
const int compressorPot = 35;
const int pumpPot = 32;

// Slide switch pins
const int motorSwitch = 25;
const int compressorSwitch = 26;
const int pumpSwitch = 27;

// Red overload LED
const int overloadLED = 18;

// Electrical parameters
const float voltage = 230.0;
const float electricityRate = 8.0;

// Energy variables
float motorEnergy = 0.0;
float compressorEnergy = 0.0;
float pumpEnergy = 0.0;

unsigned long previousTime = 0;

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  pinMode(motorSwitch, INPUT_PULLUP);
  pinMode(compressorSwitch, INPUT_PULLUP);
  pinMode(pumpSwitch, INPUT_PULLUP);

  pinMode(overloadLED, OUTPUT);

  digitalWrite(overloadLED, LOW);

  previousTime = millis();

  Serial.println("WATTWISE INDUSTRIAL ENERGY MONITOR");
  Serial.println("System Started Successfully!");
}

void loop() {

  // Read potentiometers
  int motorValue = analogRead(motorPot);
  int compressorValue = analogRead(compressorPot);
  int pumpValue = analogRead(pumpPot);

  // Read switches
  bool motorOn = digitalRead(motorSwitch) == LOW;
  bool compressorOn = digitalRead(compressorSwitch) == LOW;
  bool pumpOn = digitalRead(pumpSwitch) == LOW;

  // Calculate current
  float motorCurrent = 0;
  float compressorCurrent = 0;
  float pumpCurrent = 0;

  if (motorOn) {
    motorCurrent = (motorValue / 4095.0) * 10.0;
  }

  if (compressorOn) {
    compressorCurrent = (compressorValue / 4095.0) * 8.0;
  }

  if (pumpOn) {
    pumpCurrent = (pumpValue / 4095.0) * 6.0;
  }

  // Calculate power
  float motorPower = voltage * motorCurrent;
  float compressorPower = voltage * compressorCurrent;
  float pumpPower = voltage * pumpCurrent;

  // Overload detection
  bool motorOverload = motorCurrent > 8.0;
  bool compressorOverload = compressorCurrent > 6.4;
  bool pumpOverload = pumpCurrent > 4.8;

  // Control LED
  if (motorOverload || compressorOverload || pumpOverload) {
    digitalWrite(overloadLED, HIGH);
  }
  else {
    digitalWrite(overloadLED, LOW);
  }

  // Calculate elapsed time
  unsigned long currentTime = millis();

  float elapsedHours =
    (currentTime - previousTime) / 3600000.0;

  previousTime = currentTime;

  // Calculate energy in kWh
  motorEnergy += motorPower * elapsedHours / 1000.0;
  compressorEnergy += compressorPower * elapsedHours / 1000.0;
  pumpEnergy += pumpPower * elapsedHours / 1000.0;

  // Total calculations
  float totalPower =
    motorPower + compressorPower + pumpPower;

  float totalEnergy =
    motorEnergy + compressorEnergy + pumpEnergy;

  float estimatedBill = totalEnergy * electricityRate;

  // Display motor details
  Serial.println("\n===== WATTWISE INDUSTRIAL MONITOR =====");

  Serial.println("\n--- INDUSTRIAL MOTOR ---");

  Serial.print("Status: ");
  Serial.println(motorOn ? "ON" : "OFF");

  Serial.print("Current: ");
  Serial.print(motorCurrent, 2);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(motorPower, 2);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(motorEnergy, 6);
  Serial.println(" kWh");

  // Compressor details
  Serial.println("\n--- AIR COMPRESSOR ---");

  Serial.print("Status: ");
  Serial.println(compressorOn ? "ON" : "OFF");

  Serial.print("Current: ");
  Serial.print(compressorCurrent, 2);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(compressorPower, 2);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(compressorEnergy, 6);
  Serial.println(" kWh");

  // Pump details
  Serial.println("\n--- INDUSTRIAL PUMP ---");

  Serial.print("Status: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  Serial.print("Current: ");
  Serial.print(pumpCurrent, 2);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(pumpPower, 2);
  Serial.println(" W");

  Serial.print("Energy: ");
  Serial.print(pumpEnergy, 6);
  Serial.println(" kWh");

  // Machine health
  Serial.println("\n===== MACHINE HEALTH =====");

  Serial.println(motorOverload ? "Motor: OVERLOAD" : "Motor: NORMAL");

  Serial.println(compressorOverload ?
    "Compressor: OVERLOAD" : "Compressor: NORMAL");

  Serial.println(pumpOverload ? "Pump: OVERLOAD" : "Pump: NORMAL");

  // Total consumption
  Serial.println("\n===== TOTAL CONSUMPTION =====");

  Serial.print("Total Power: ");
  Serial.print(totalPower, 2);
  Serial.println(" W");

  Serial.print("Total Energy: ");
  Serial.print(totalEnergy, 6);
  Serial.println(" kWh");

  Serial.print("Estimated Bill: Rs. ");
  Serial.println(estimatedBill, 2);

  Serial.println("==============================");

  delay(1000);
}
