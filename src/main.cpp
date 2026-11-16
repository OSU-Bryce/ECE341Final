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
#define SCREEN_ADDRESS  0x3C // See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

// Define display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // Set serial baud rate for debugging
  Serial.begin(9600);

  // Wait for display to initialize
  delay(500);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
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
  display.setTextSize(1);                     // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setTextSize(2);                     // Draw 2X-scale text
}

void loop() {
  // Put main code here, to run repeatedly:

  /* General form
  *  Clear the display buffer
  *  Get data from LiDAR sensor
  *  Set display buffer
  *  Display buffer on the screen
  *  wait for a short period of time (maybe 500ms)
  */

  display.clearDisplay();                     // Clear display buffer
  display.setCursor(0,0);                     // Start at top-left corner

  double dist = 5.0; // Placeholder for distance reading from LiDAR sensor

  char buffer[sizeof(dist+1)];                    // Setup buffer
  snprintf(buffer, sizeof(buffer), "%.2f", dist); // Convert distance to string with 2 decimal places
  strcat(buffer, " cm");                          // Append " cm" to the distance string
  
  display.println(F("Distance: "));               // Set text to display
  display.print(buffer);                          // Display the distance value
  display.display();                              // Display the text on the screen

  delay(500);                                      // Wait for 500 milliseconds before next reading
}

/* Example function to demonstrate various text styles on the OLED display
void testdrawstyles(void) {
  display.clearDisplay();

  display.setTextSize(1);             // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(0,0);             // Start at top-left corner
  display.println(F("Hello, world!"));

  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); // Draw 'inverse' text
  display.println(3.141592);

  display.setTextSize(2);             // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.print(F("0x")); display.println(0xDEADBEEF, HEX);

  display.display();
  delay(2000);
}
*/