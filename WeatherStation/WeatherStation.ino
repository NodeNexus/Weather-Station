/*
 * Arduino weather station
 * BME280 on a 16x2 I2C display. Alternates between temperature and humidity,
 * and pressure with its three-hour trend, which is what hints at the weather.
 */
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <LiquidCrystal_I2C.h>

const float ALTITUDE_M = 310;  // your height above sea level, so pressure matches forecasts
const unsigned long PAGE_MS = 4000, TREND_MS = 10UL * 60000;
const byte TREND_POINTS = 18;  // three hours

Adafruit_BME280 bme;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if the screen stays blank
bool sensorFound = false;
float pressures[TREND_POINTS];
byte pressureCount = 0;

void printLine(byte row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);
  lcd.setCursor(0, row);
  lcd.print(line);
}

void rememberPressure(float value) {
  if (pressureCount == TREND_POINTS) memmove(pressures, pressures + 1, (TREND_POINTS - 1) * sizeof(float));
  else pressureCount++;
  pressures[pressureCount - 1] = value;
}

const char *trend(float now) {
  if (pressureCount < 6) return "Trend in 1 hour";
  const float change = now - pressures[0];
  if (change > 1.5) return "Rising, clearing";
  if (change < -1.5) return "Falling, unrest";
  return "Steady";
}

void showPage(bool pressurePage, float celsius, float humidity, float pressure) {
  char number[8], text[17];
  if (pressurePage) {
    dtostrf(pressure, 0, 1, number);
    snprintf(text, sizeof(text), "%s hPa", number);
    printLine(0, text);
    printLine(1, trend(pressure));
  } else {
    dtostrf(celsius, 0, 1, number);
    snprintf(text, sizeof(text), "%s%cC", number, 223);  // 223 is the degree sign on these displays
    printLine(0, text);
    snprintf(text, sizeof(text), "%d%% humidity", (int)(humidity + 0.5));
    printLine(1, text);
  }
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {
  static unsigned long lastTrend = 0;
  static bool pressurePage = false;
  if (!sensorFound) sensorFound = bme.begin(0x76) || bme.begin(0x77);
  const float celsius = sensorFound ? bme.readTemperature() : NAN;
  if (isnan(celsius)) {
    sensorFound = false;
    printLine(0, "No BME280");
    printLine(1, "Check wiring");
    delay(1000);
    return;
  }
  const float humidity = bme.readHumidity();
  const float pressure = bme.seaLevelForAltitude(ALTITUDE_M, bme.readPressure() / 100.0F);
  if (pressureCount == 0 || millis() - lastTrend >= TREND_MS) {
    lastTrend = millis();
    rememberPressure(pressure);
  }
  showPage(pressurePage, celsius, humidity, pressure);
  pressurePage = !pressurePage;
  Serial.print(celsius, 1);
  Serial.print(',');
  Serial.print(humidity, 0);
  Serial.print(',');
  Serial.println(pressure, 1);
  delay(PAGE_MS);
}
