//example code from https://registry.platformio.org/libraries/adafruit/Adafruit_VL53L0X/examples/vl53l0x/vl53l0x.ino

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();


void setup() {
    Serial.begin(115200);
    

// wait until serial port opens for native USB devices
  while (! Serial) {
    delay(1);
  }
  //activating the sensor in high accuracy mode
  Serial.println("Adafruit VL53L0X test");
  if (!lox.begin(VL53L0X_I2C_ADDR, true, &Wire, (Adafruit_VL53L0X::VL53L0X_Sense_config_t)Adafruit_VL53L0X::VL53L0X_SENSE_HIGH_ACCURACY)) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
  // power 
  Serial.println(F("VL53L0X API Simple Ranging example\n\n")); 
}


void loop() {
  VL53L0X_RangingMeasurementData_t measure;
    
  Serial.print("Reading a measurement... ");
  lox.rangingTest(&measure, false); // pass in 'true' to get debug data printout!

  if (measure.RangeStatus != 4) {  // phase failures have incorrect data
    Serial.print("Distance (mm): "); Serial.println(measure.RangeMilliMeter - 10); //offset distance by 10mm, TODO: more in depth calibration at longer distances
  } else {
    Serial.println(" out of range ");
  }
    
  delay(100);
}
