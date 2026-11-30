/********************************************************************************************
* Authors: Bryce Dreyer, Logan Cushman, Tyler Cea
* Date: 11/12/2026
* Description:  This file contains C++ code for a ESP32S which controls a SSD1306 OLED display,
*               and VL53L0X LiDAR distance sensor. Distance readings are displayed on the OLED screen. 
*               This system uses a polling based approach, where distance is constantly read from the
*               LiDAR sensor and displayed on the OLED screen. 
*********************************************************************************************/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_VL53L0X.h>
#include <arduino.h>

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
#define SCREEN_WIDTH    128  // OLED display width, in pixels
#define SCREEN_HEIGHT   64   // OLED display height, in pixels
#define OLED_RESET      -1   // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS  0x3C // See datasheet for Address; often 0x3C but may be 0x3D

// Create an instance of the VL53L0X sensor
Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// Define display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.println(F("Beginning setup... \n \n"));

  // Set serial baud rate for debugging
  Serial.begin(9600);

  // Wait for display to initialize
  delay(500);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Initialize the VL53L0X sensor in high accuracy mode
  if (!lox.begin(VL53L0X_I2C_ADDR, true, &Wire, (Adafruit_VL53L0X::VL53L0X_Sense_config_t)Adafruit_VL53L0X::VL53L0X_SENSE_HIGH_ACCURACY)) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }

  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen, as
  // requested by Adafruit.
  display.display();
  delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();

  // Setup text display
  display.setTextSize(1);                     // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setTextSize(2);                     // Draw 2X-scale text
}

void loop() {
  display.clearDisplay();                     // Clear display buffer
  display.setCursor(0,0);                     // Start at top-left corner

  double dist = 5.0; // Placeholder for distance reading from LiDAR sensor

  VL53L0X_RangingMeasurementData_t measure;
    
  Serial.print("Reading a measurement... ");
  lox.rangingTest(&measure, false); // pass in 'true' to get debug data printout!

  if (measure.RangeStatus != 4) {  // phase failures have incorrect data
    Serial.print("Distance (mm): "); Serial.println(measure.RangeMilliMeter - 10); //offset distance by 10mm, TODO: more in depth calibration at longer distances
    dist = (double)(measure.RangeMilliMeter - 10) / 10; // Convert mm to cm
  } else {
    Serial.println(" out of range ");
  }

  char buffer[sizeof(dist+1)];                    // Setup buffer
  snprintf(buffer, sizeof(buffer), "%.2f", dist); // Convert distance to string with 2 decimal places
  strcat(buffer, " cm");                          // Append " cm" to the distance string
  
  display.println(F("Distance: "));               // Set text to display
  display.print(buffer);                          // Display the distance value
  display.display();                              // Display the text on the screen

  delay(500);                                      // Wait for 500 milliseconds before next reading
}