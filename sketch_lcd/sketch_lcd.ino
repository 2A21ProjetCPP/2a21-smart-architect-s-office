#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // adapte l'adresse si besoin

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n'); // lire jusqu'à fin de ligne
    lcd.clear();
    lcd.setCursor(0, 0); // ligne 0
    lcd.print(data);

    // lire la deuxième ligne
    while (!Serial.available()); // attendre la suite
    String timeData = Serial.readStringUntil('\n');
    lcd.setCursor(0, 1); // ligne 1
    lcd.print(timeData);
  }
}
