#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- PIN SETTINGS ----------------
const int piezoPin = A0;
const int ledPin = 13;

// ---------------- STEP SETTINGS ----------------
// Adjust this after testing your piezo.
// Typical starting value: 80
const int threshold = 80;

// Prevents one footstep from being counted many times
const unsigned long debounceTime = 300;

// ---------------- VARIABLES ----------------
int stepCount = 0;

bool stepDetected = false;
unsigned long lastStepTime = 0;

float stepVoltage = 0.0;
float totalVoltage = 0.0;

// Arduino Uno ADC reference voltage
const float referenceVoltage = 5.0;

// ADC resolution: 10-bit = 0 to 1023
const float adcResolution = 1023.0;


void setup()
{
  Serial.begin(9600);

  pinMode(piezoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("FOOTSTEP POWER");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Steps: 0");
  lcd.setCursor(0, 1);
  lcd.print("Volt: 0.00V");
}


void loop()
{
  // Read piezo sensor
  int sensorValue = analogRead(piezoPin);

  // Convert ADC value to voltage
  float voltage = (sensorValue * referenceVoltage) / adcResolution;

  // Display sensor value in Serial Monitor
  Serial.print("Sensor: ");
  Serial.print(sensorValue);

  Serial.print("   Voltage: ");
  Serial.print(voltage, 2);

  Serial.println(" V");


  // ------------------------------------------------
  // STEP DETECTION
  // ------------------------------------------------

  if (sensorValue >= threshold && !stepDetected)
  {
    // Check debounce time
    if (millis() - lastStepTime >= debounceTime)
    {
      stepDetected = true;
      lastStepTime = millis();

      // Increase step count
      stepCount++;

      // Save voltage generated at this step
      stepVoltage = voltage;

      // Add to total generated voltage reading
      totalVoltage += stepVoltage;

      // Turn LED ON
      digitalWrite(ledPin, HIGH);

      // Show step information
      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Step: ");
      lcd.print(stepCount);

      lcd.setCursor(0, 1);
      lcd.print("Volt:");
      lcd.print(stepVoltage, 2);
      lcd.print("V");

      // Serial Monitor
      Serial.println("--------------------");
      Serial.print("STEP DETECTED: ");
      Serial.println(stepCount);

      Serial.print("Voltage: ");
      Serial.print(stepVoltage, 2);
      Serial.println(" V");

      Serial.println("--------------------");
    }
  }


  // ------------------------------------------------
  // WAIT UNTIL PIEZO SIGNAL FALLS
  // ------------------------------------------------

  if (sensorValue < threshold)
  {
    stepDetected = false;

    digitalWrite(ledPin, LOW);
  }


  delay(20);
}