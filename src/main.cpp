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
#include <Arduino.h>

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
#define SCREEN_WIDTH    128  // OLED display width, in pixels
#define SCREEN_HEIGHT   64   // OLED display height, in pixels
#define OLED_RESET      -1   // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS  0x3C // See datasheet for Address; often 0x3C but may be 0x3D

#define SENSOR_OFFSET_MM -15  //

#define debug true           // Set to true to enable debug output

// Create an instance of the VL53L0X sensor
Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// Define display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // Set serial baud rate for debugging
  Serial.begin(9600);

  if(debug == true) 
    Serial.println(F("Beginning setup... \n \n"));

  // Wait for display to initialize
  delay(500);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    if(debug == true)
      Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Initialize the VL53L0X sensor in high accuracy mode
  if (!lox.begin(VL53L0X_I2C_ADDR, true, &Wire, (Adafruit_VL53L0X::VL53L0X_Sense_config_t)Adafruit_VL53L0X::VL53L0X_SENSE_HIGH_ACCURACY)) {
    if(debug == true)
      Serial.println(F("Failed to boot VL53L0X"));
    for(;;); // Don't proceed, loop forever
  }

  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen, as
  // requested by Adafruit.
  display.display();
  delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();

  // Setup text display
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setTextSize(2);                     // Draw 2X-scale text
}

void loop() {
  display.clearDisplay();                     // Clear display buffer
  display.setCursor(0,0);                     // Start at top-left corner

  double dist = -25.0; // Placeholder for distance reading from LiDAR sensor

  // Create a measurement object to hold the distance data
  VL53L0X_RangingMeasurementData_t measure;
    
  if (debug == true) 
    Serial.print("Reading a measurement... ");
  
  lox.rangingTest(&measure, debug); // pass in 'true' to get debug data printout!

  if (measure.RangeStatus == 0) {    // 0 = valid measurement
    dist = measure.RangeMilliMeter + SENSOR_OFFSET_MM;
    if (dist < 0) 
      dist = 0;

    if (debug == true) {
      Serial.print("Distance (mm): ");
      Serial.println(dist);
    }
  } 
  else if (measure.RangeStatus == 4) {  // 4 = phase out of limits, i.e. out of range
    if (debug == true)
      Serial.println("Out of range");
  } 
  else {
    if (debug == true) {
      Serial.print("Measurement failed, status ");
      Serial.println(measure.RangeStatus);
    }
  }

  char buffer[20];                                // Setup buffer
  snprintf(buffer, sizeof(buffer), "%.2f", dist); // Convert distance to string with 2 decimal places
  strcat(buffer, " mm");                          // Append " mm" to the distance string
  
  display.println(F("Distance: "));               // Set text to display
  display.print(buffer);                          // Display the distance value
  display.display();                              // Display the text on the screen

  delay(500);                                     // Wait for 500 milliseconds before next reading
}