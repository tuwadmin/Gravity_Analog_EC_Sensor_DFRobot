/*
  DFRobot Analog EC Meter - EC sensor only
  Product SKU: DFR0300

  This version:
  - Uses the DFRobot_EC library
  - Removes the DS18B20 temperature sensor
  - Uses a fixed temperature of 75°F / 23.9°C
  - Supports calibration commands through Serial Monitor

  Wiring:
    EC meter +      -> 5V
    EC meter -      -> GND
    EC meter output -> A1
*/

#include "DFRobot_EC.h"
#include <EEPROM.h>

#define EC_PIN A1

DFRobot_EC ec;

float voltage = 0;
float ecValue = 0;

// Fixed temperature for now.
// 75°F = about 23.9°C
float temperature = 23.9;

void setup() {
  Serial.begin(115200);

  // Start the DFRobot EC library.
  // This also loads saved calibration values from EEPROM.
  ec.begin();

  Serial.println("DFRobot Analog EC Meter");
  Serial.println("Temperature sensor disabled.");
  Serial.println("Using fixed temperature: 75 F / 23.9 C");
  Serial.println();
  Serial.println("Calibration commands:");
  Serial.println("enterec  -> enter EC calibration mode");
  Serial.println("calec    -> calibrate using current solution");
  Serial.println("exitec   -> save calibration and exit");
  Serial.println();
}

void loop() {
  static unsigned long timepoint = millis();

  // Read and print EC once every 2 seconds.
  if (millis() - timepoint > 2000U) {
    timepoint = millis();

    // Read voltage from EC board.
    // Arduino Uno ADC range is 0-1023, mapped to 0-5000 mV.
    voltage = analogRead(EC_PIN) / 1024.0 * 5000;

    // Convert voltage to EC using the DFRobot_EC library
    // and the fixed temperature value.
    ecValue = ec.readEC(voltage, temperature);

    Serial.print("temperature:");
    Serial.print(temperature, 1);
    Serial.print("^C / 75^F");

    Serial.print("  voltage:");
    Serial.print(voltage, 0);
    Serial.print("mV");

    Serial.print("  EC:");
    Serial.print(ecValue, 2);
    Serial.println(" ms/cm");
  }

  // This listens for calibration commands from Serial Monitor:
  // enterec, calec, exitec
  ec.calibration(voltage, temperature);
}