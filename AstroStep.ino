#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

// Hardware Pins
const int PIN_POT_LEFT = A0;
const int PIN_POT_RIGHT = A1;
const int PIN_SERVO = 9;
const int PIN_BUZZER = 8;
const int PIN_LED = 13;

// Constants
const int ENERGY_THRESHOLD = 800;
const unsigned long TELEMETRY_INTERVAL = 1000;
const int EEPROM_ADDR_ERROR_COUNT = 0;

// Objects
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo loadManager;

// Globals
unsigned long lastTelemetryTime = 0;
int errorCount = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  
  loadManager.attach(PIN_SERVO);
  loadManager.write(0);
  
  lcd.init();
  lcd.backlight();
  
  errorCount = EEPROM.read(EEPROM_ADDR_ERROR_COUNT);
  Serial.print("AstroStep Energy System Initialized. Historical Errors: ");
  Serial.println(errorCount);
}

void logError() {
  errorCount++;
  EEPROM.write(EEPROM_ADDR_ERROR_COUNT, errorCount);
  tone(PIN_BUZZER, 1000, 200);
}

void loop() {
  unsigned long currentMillis = millis();
  
  int valLeft = analogRead(PIN_POT_LEFT);
  int valRight = analogRead(PIN_POT_RIGHT);
  
  // Validation check
  if (valLeft < 0 || valLeft > 1023 || valRight < 0 || valRight > 1023) {
    logError();
  }

  int totalEnergy = (valLeft + valRight) / 2;

  // Logic: Load Management
  if (totalEnergy > ENERGY_THRESHOLD) {
    loadManager.write(90);
    digitalWrite(PIN_LED, HIGH);
  } else {
    loadManager.write(0);
    digitalWrite(PIN_LED, LOW);
  }

  // Non-blocking Telemetry
  if (currentMillis - lastTelemetryTime >= TELEMETRY_INTERVAL) {
    lastTelemetryTime = currentMillis;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Energy: ");
    lcd.print(totalEnergy);
    lcd.setCursor(0, 1);
    lcd.print("Status: ");
    lcd.print(totalEnergy > ENERGY_THRESHOLD ? "CHARGING" : "IDLE");
  }
}