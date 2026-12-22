// Automatic_Street_Light_Project_Using_Arduino Uno/Nano

#include <Arduino.h>

// Initialise Digital Pin 2 as output pin
#define Out 2

// Set the output to be active LOW (true if relay module is active LOW, false if active HIGH)
#define isActiveLow true

void setup()
{
  // Initialise Serial Monitor to read LDR values
  Serial.begin(9600);

  pinMode(Out, OUTPUT);                        // Set D2 as output
  digitalWrite(Out, isActiveLow ? HIGH : LOW); // default state (OFF)
}

void loop()
{
  static int brightness; // Initialise variable for reading input from A1

  brightness = analogRead(A1); // Read analog value from A1 and convert it
                               // into a 10-bit digital value (ADC)

  Serial.println(brightness); // Print converted digital value on Serial Monitor

  delay(50); // Add delay for readable output

  if (brightness <= 120) // Check if value is less than or equal to 120
  {
    digitalWrite(Out, isActiveLow ? LOW : HIGH); // Turn ON the output (LED)
  }
  else if (brightness >= 200) // Check if value is greater than or equal to 200
  {
    digitalWrite(Out, isActiveLow ? HIGH : LOW); // Turn OFF the output (LED)
  }
}