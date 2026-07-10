///////////////////////////////////////////
// Sensor Dashboard
//
// Entry point for the application.
//
// Initializes all hardware drivers and
// periodically updates the sensor data
// and dashboard display.
///////////////////////////////////////////
#include <Arduino.h>

#include "bme280.h"
#include "dashboard.h"
#include "graphics.h"
#include "i2cmodule.h"
#include "lcd.h"
#include "mpu6050.h"
#include "rtc.h"
#include "spimodule.h"

///////////////////////////////////////////
// System Initialization
//
// Runs once after reset. Initializes all
// hardware drivers and application
// modules.
///////////////////////////////////////////
void setup()
{
    Serial.begin(115200);       // Initialize serial communication

    spiInit();                  // Initialize SPI driver

    lcdInit();                  // Initialize LCD controller

    graphicsInit();             // Initialize graphics library

    i2cInit();                  // Initialize I2C driver

    rtcInit();                  // Initialize real-time clock

    bme280Init();               // Initialize environmental sensor

    mpu6050Init();              // Initialize IMU

    dashboardInit();            // Draw dashboard interface

}

///////////////////////////////////////////
// Main Application Loop
//
// Periodically updates sensor data and
// refreshes the dashboard display.
///////////////////////////////////////////
void loop()
{
    ///////////////////////////////////////
    // Update Sensors
    ///////////////////////////////////////
    bme280Update();
    mpu6050Update();

    ///////////////////////////////////////
    // Update User Interface
    ///////////////////////////////////////
    dashboardUpdate();
}

