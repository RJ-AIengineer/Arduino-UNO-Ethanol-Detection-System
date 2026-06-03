#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin configuration
const int analogPinMQ3 = A0;    // Analog pin for MQ-3 sensor output
const int analogPinMQ135 = A1;  // Analog pin for MQ-135 sensor output

// Calibration parameters for MQ-3
const float CALIBRATION_SLOPE_MQ3 = 0.1;       // Replace with your actual value
const float CALIBRATION_INTERCEPT_MQ3 = 0.2;   // Replace with your actual value

// Calibration parameters for MQ-135
const float CALIBRATION_SLOPE_MQ135 = 0.3;     // Replace with your actual value
const float CALIBRATION_INTERCEPT_MQ135 = 0.4; // Replace with your actual value

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change the address (0x27) according to your LCD module

// Flag variable to track if it's the first time running
bool isFirstRun = true;

void setup() {
  lcd.begin();  // Initialize the LCD
  lcd.backlight();   // Turn on the backlight
  Serial.begin(9600);

  // Print welcome message only on the first run
  if (isFirstRun) {
    lcd.clear();
    lcd.print("WELCOME RJPJVB");
    delay(2500);  // Adjust delay as needed
    lcd.clear();
    lcd.print("Loading");
    for (int i = 0; i < 3; i++) {  // Print 3 dots
      lcd.print(".");
      delay(1000);  // 1-second delay between dots
    }
    lcd.clear();
    lcd.print("READY TO TEST");
    delay(3000);  // Adjust delay as needed
    isFirstRun = false;  // Set the flag to false after printing the message
  }
}

void loop() {
  // Read analog voltage from MQ-3 sensor
  int sensorValueMQ3 = analogRead(analogPinMQ3);
  float voltageMQ3 = sensorValueMQ3 * (5.0 / 1023.0);

  // Read analog voltage from MQ-135 sensor
  int sensorValueMQ135 = analogRead(analogPinMQ135);
  float voltageMQ135 = sensorValueMQ135 * (5.0 / 1023.0);
  float ethanolConcentrationMQ135 = CALIBRATION_SLOPE_MQ135 * voltageMQ135 + CALIBRATION_INTERCEPT_MQ135;

  // Display the results on LCD
  lcd.clear();
  lcd.setCursor(10, 1);
  lcd.print("AC:");
  lcd.print(sensorValueMQ3);

  lcd.setCursor(0, 1);
  lcd.print("MQ-135:");
  lcd.print(sensorValueMQ135);
  lcd.setCursor(0, 0);
  lcd.print("EC:");
  lcd.print(ethanolConcentrationMQ135);

  // Check the EC value and display the corresponding message after 5 seconds
  if (ethanolConcentrationMQ135 < 0.9) {
    delay(1000);
    lcd.clear();
    lcd.print("Ready to drink");
  } else if (ethanolConcentrationMQ135 >= 0.9 && ethanolConcentrationMQ135 <= 0.99) {
    delay(1000);
    lcd.clear();
    lcd.print("Avoid to drink");
  } else {
    delay(1000);
    lcd.clear();
    lcd.print("Danger to drink");
  }

  delay(2000);  // Adjust the delay according to your application
}
