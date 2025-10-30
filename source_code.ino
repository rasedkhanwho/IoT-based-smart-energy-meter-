#define BLYNK_TEMPLATE_ID "TMPL61mqBNroJ"
#define BLYNK_TEMPLATE_NAME "smart energy meter"
#define BLYNK_AUTH_TOKEN "HKqNXBEhVUPynhcBU2eycuRbxy_AvdLV"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "ACS712.h"
#include <ZMPT101B.h>
#include <EEPROM.h>

char ssid[] = "iQOO";
char pass[] = "00000000";

ACS712 ACS(34, 3.3, 4095, 66);   // ACS712 30A
ZMPT101B voltageSensor(35, 50.0);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int calibration_factor = 120;

float energy_Wh = 0.0;      // Energy in watt-hour
unsigned long lastUpdate = 0;

#define EEPROM_SIZE 512
#define ENERGY_ADDR 0  // EEPROM address for energy (Wh)

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0, V1, V2, V3);
}

void setup() {
  Serial.begin(115200);

  EEPROM.begin(EEPROM_SIZE);
  energy_Wh = EEPROM.readFloat(ENERGY_ADDR);
  if (isnan(energy_Wh)) energy_Wh = 0.0;

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Energy Meter");
  delay(1500);

  ACS.autoMidPoint();
  voltageSensor.setSensitivity(578.0f);

  lcd.clear();
  lcd.print("Connecting WiFi");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1000);

  lastUpdate = millis();
}

float readCurrent() {
  const int samples = 50;
  float sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += ACS.mA_AC();
    delay(2);
  }
  float avg_mA = sum / samples;
  float mA = abs(avg_mA) - calibration_factor;
  if (mA < 15) mA = 0;
  return mA / 1000.0;
}

float readVoltage() {
  const int samples = 50;
  float sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += voltageSensor.getRmsVoltage();
    delay(2);
  }
  float avgVoltage = sum / samples;
  avgVoltage -= 3.4;  // offset correction
  if (avgVoltage < 15) avgVoltage = 0;
  return avgVoltage;
}

void loop() {
  Blynk.run();

  // Read averaged voltage and current 
  float voltage = readVoltage();
  float current = readCurrent();
  float power = voltage * current;

  unsigned long now = millis();
  float elapsedHours = (now - lastUpdate) / 3600000.0;
  energy_Wh += power * elapsedHours;
  lastUpdate = now;

  static unsigned long lastSave = 0;
  if (millis() - lastSave > 10000) { // every 10 seconds
    EEPROM.writeFloat(ENERGY_ADDR, energy_Wh);
    EEPROM.commit();
    lastSave = millis();
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 1);
  lcd.print("V C:");
  lcd.print(current, 2);
  lcd.print("A");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power, 1);
  lcd.print("W U:");
  lcd.print(energy_Wh / 1000.0, 2);
  lcd.print("kWh");

  Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
  Serial.print("Current: "); Serial.print(current); Serial.println(" A");
  Serial.print("Power: "); Serial.print(power); Serial.println(" W");
  Serial.print("Energy: "); Serial.print(energy_Wh / 1000.0); Serial.println(" kWh");
  Serial.println("-----------------------------");

  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, power);
  Blynk.virtualWrite(V3, energy_Wh / 1000.0);

  delay(1000);
}
