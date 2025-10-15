//
// Created by Tom Danvers on 02/01/2022.
// 2022 TeamSunride.
//

#include <Arduino.h>
#include "BNO055.h"

const byte I2C_ADDRESS = 0x29;
const uint32_t BAUD_RATE = 1500000;

BNO055 sensor(I2C_ADDRESS, &Wire);

void setup() {
    Serial.begin(BAUD_RATE);
    Wire.begin();
    sensor.begin();
    sensor.setOperationMode(CONFIGMODE);
    sensor.setPageID(1);
    sensor.writeRegister(BNO055_ACC_CONFIG, 0b00011100);
    sensor.setPageID(0);
    sensor.setOperationMode(ACCONLY);
}

void loop() {
    Vector<double> accelVector = sensor.getRawAcceleration();
    Serial.println((String)accelVector.getX() + "," + (String)accelVector.getY() + ","
                   + (String)accelVector.getZ() + ",");
}
