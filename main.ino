#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

DHTesp dhtSensor;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  dhtSensor.setup(15, DHTesp::DHT22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  TempAndHumidity data = dhtSensor.getTempAndHumidity();
  
  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("ERR,ERR");
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    lcd.setCursor(0, 1);
    lcd.print("Check wiring    ");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Temp: " + String(data.temperature, 1) + " C   ");
    lcd.setCursor(0, 1);
    lcd.print("Hum:  " + String(data.humidity, 1) + " %   ");
    
    Serial.println(String(data.temperature, 1) + "," + String(data.humidity, 1));
  }
  
  delay(2000);
}
