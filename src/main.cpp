#include <Arduino.h>

const uint8_t WATER_SENSOR_PIN = A0;
const uint8_t SOIL_SENSOR_PIN  = A1;
const uint8_t RAIN_SENSOR_PIN  = A2;

const uint8_t GREEN_LED_PIN    = 2;
const uint8_t YELLOW_LED_PIN   = 3;
const uint8_t RED_LED_PIN      = 4;

const int WATER_EMPTY_RAW = 15;
const int WATER_FULL_RAW  = 185;

const int SOIL_DRY_RAW = 1005;
const int SOIL_WET_RAW = 150;

const int RAIN_DRY_RAW = 1000;
const int RAIN_WET_RAW = 300;

void setLeds(bool green, bool yellow, bool red) {
  digitalWrite(GREEN_LED_PIN,  green  ? LOW : HIGH);
  digitalWrite(YELLOW_LED_PIN, yellow ? LOW : HIGH);
  digitalWrite(RED_LED_PIN,    red    ? LOW : HIGH);
}

int readAverageRaw(uint8_t pin, uint8_t samples = 10) {
  long total = 0;
  for (uint8_t i = 0; i < samples; i++) {
    total += analogRead(pin);
    delay(5);
  }
  return total / samples;
}

void setup() {
  Serial.begin(9600);

  pinMode(WATER_SENSOR_PIN, INPUT);
  pinMode(SOIL_SENSOR_PIN, INPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  setLeds(false, false, false);
  Serial.println("RAINOVA 3-Sensor Monitor Active (Water, Soil, Rain)");
  Serial.println("------------------------------------------------------------------");
}

void loop() {
  int waterRaw     = readAverageRaw(WATER_SENSOR_PIN, 10);
  float waterVolts = waterRaw * (5.0 / 1023.0);
  int waterPct     = constrain(map(waterRaw, WATER_EMPTY_RAW, WATER_FULL_RAW, 0, 100), 0, 100);

  const char* waterStatus;
  const char* activeLed;

  if (waterPct < 25) {
    setLeds(true, false, false);
    waterStatus = "EMPTY";
    activeLed   = "GREEN (D2)";
  } else if (waterPct < 85) {
    setLeds(false, true, false);
    waterStatus = "HALF";
    activeLed   = "YELLOW (D3)";
  } else {
    setLeds(false, false, true);
    waterStatus = "FULL";
    activeLed   = "RED (D4)";
  }

  int soilRaw     = readAverageRaw(SOIL_SENSOR_PIN, 10);
  float soilVolts = soilRaw * (5.0 / 1023.0);
  int soilPct     = constrain(map(soilRaw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100), 0, 100);

  const char* soilStatus;
  if (soilPct < 40) {
    soilStatus = "DRY";
  } else if (soilPct <= 75) {
    soilStatus = "MOIST";
  } else {
    soilStatus = "WET";
  }

  int rainRaw     = readAverageRaw(RAIN_SENSOR_PIN, 10);
  float rainVolts = rainRaw * (5.0 / 1023.0);
  int rainPct     = constrain(map(rainRaw, RAIN_DRY_RAW, RAIN_WET_RAW, 0, 100), 0, 100);

  const char* rainStatus;
  if (rainPct < 15) {
    rainStatus = "DRY (No Rain)";
  } else if (rainPct <= 60) {
    rainStatus = "LIGHT RAIN";
  } else {
    rainStatus = "HEAVY RAIN";
  }

  Serial.print("[WATER] Raw A0: ");
  Serial.print(waterRaw);
  Serial.print(" (");
  Serial.print(waterVolts, 2);
  Serial.print("V) | Level: ");
  Serial.print(waterPct);
  Serial.print("% | Status: ");
  Serial.print(waterStatus);
  Serial.print(" | LED: ");
  Serial.println(activeLed);

  Serial.print("[SOIL]  Raw A1: ");
  Serial.print(soilRaw);
  Serial.print(" (");
  Serial.print(soilVolts, 2);
  Serial.print("V) | Moisture: ");
  Serial.print(soilPct);
  Serial.print("% | Status: ");
  Serial.println(soilStatus);

  Serial.print("[RAIN]  Raw A2: ");
  Serial.print(rainRaw);
  Serial.print(" (");
  Serial.print(rainVolts, 2);
  Serial.print("V) | Rain: ");
  Serial.print(rainPct);
  Serial.print("% | Status: ");
  Serial.println(rainStatus);

  Serial.println("------------------------------------------------------------------");

  delay(500);
}