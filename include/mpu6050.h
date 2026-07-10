#ifndef MPU6050_H
#define MPU6050_H

#include <Arduino.h>

///////////////////////////////////////////
// Sensor Data
///////////////////////////////////////////

struct Mpu6050Data
{
    uint32_t timestamp;

    float accelX;
    float accelY;
    float accelZ;

    float gyroX;
    float gyroY;
    float gyroZ;

    float temperature;
};

///////////////////////////////////////////
// Public Interface
///////////////////////////////////////////

bool mpu6050Init(void);

void mpu6050Update(void);

bool mpu6050Calibrate(void);

const Mpu6050Data *mpu6050GetData(void);

#endif