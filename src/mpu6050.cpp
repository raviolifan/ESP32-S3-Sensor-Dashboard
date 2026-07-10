///////////////////////////////////////////
// MPU6050 Driver
//
// Provides an interface for initializing,
// configuring, and reading data from the
// MPU6050 6-axis IMU over I2C.
///////////////////////////////////////////
#include <Arduino.h>

#include "mpu6050.h"

#include "i2cmodule.h"

///////////////////////////////////////////
// MPU6050 I2C Address
///////////////////////////////////////////
//
// AD0 tied HIGH selects address 0x69.
// AD0 tied LOW selects address 0x68.
//
constexpr uint8_t MPU6050_ADDRESS = 0x69;           // AD0 is tied hig


///////////////////////////////////////////
// MPU6050 Register Addresses
///////////////////////////////////////////
constexpr uint8_t MPU6050_WHO_AM_I     = 0x75;

constexpr uint8_t MPU6050_PWR_MGMT_1   = 0x6B;

constexpr uint8_t MPU6050_ACCEL_XOUT_H = 0x3B;

constexpr uint8_t MPU6050_SMPLRT_DIV   = 0x19;      // 125 Hz sample rate
constexpr uint8_t MPU6050_CONFIG       = 0x1A;      // Low-pass filter ≈44 Hz
constexpr uint8_t MPU6050_GYRO_CONFIG  = 0x1B;      // +- 250 degree/s
constexpr uint8_t MPU6050_ACCEL_CONFIG = 0x1C;      // +-2g

///////////////////////////////////////////
// Conversion Constants
///////////////////////////////////////////
//
// Scale factors for the configured sensor
// ranges.
//
constexpr float ACCEL_SCALE_2G = 16384.0f;
constexpr float GYRO_SCALE_250DPS = 131.0f;

///////////////////////////////////////////
// Private Data
///////////////////////////////////////////
//
// Cached sensor readings and calibration
// values.
//
static Mpu6050Data sensorData;

static float gyroOffsetX = 0.0f;
static float gyroOffsetY = 0.0f;
static float gyroOffsetZ = 0.0f;

///////////////////////////////////////////
// Private Functions
///////////////////////////////////////////

///////////////////////////////////////////
// Read WHO_AM_I Register
//
// Reads the device identification register
// to verify communication with the sensor.
///////////////////////////////////////////
static bool mpu6050ReadWhoAmI(
    uint8_t *id)
{
    return i2cReadRegister(
        MPU6050_ADDRESS,
        MPU6050_WHO_AM_I,
        id);
}

///////////////////////////////////////////
// Read Big-Endian Signed Integer
//
// Combines two consecutive bytes into a
// signed 16-bit value.
///////////////////////////////////////////
static int16_t readS16BE(
    const uint8_t *buffer,
    int index)
{
    return (int16_t)(
        ((uint16_t)buffer[index] << 8) |
         buffer[index + 1]);
}

///////////////////////////////////////////
// Initialize MPU6050
//
// Verifies communication, wakes the sensor,
// and configures the sample rate,
// accelerometer range, and gyroscope range.
///////////////////////////////////////////
bool mpu6050Init(void)
{
    uint8_t id;

    // Read WHO_AM_I register
    if (!mpu6050ReadWhoAmI(&id))
    {
        return false;
    }

    Serial.printf( "MPU6050 ID: 0x%02X\n", id);

    // Wake up the Sensor
    if (!i2cWriteRegister(
            MPU6050_ADDRESS,
            MPU6050_PWR_MGMT_1,
            0x00))
    {
        return false;
    }

    uint8_t value;

    if (!i2cReadRegister(
            MPU6050_ADDRESS,
            MPU6050_PWR_MGMT_1,
            &value))
    {
        return false;
    }

    // Configure sensor
    if (!i2cWriteRegister(
            MPU6050_ADDRESS,
            MPU6050_SMPLRT_DIV,
            0x07))
    {
        return false;
    }

    if (!i2cWriteRegister(
            MPU6050_ADDRESS,
            MPU6050_CONFIG,
            0x03))
    {
        return false;
    }

    if (!i2cWriteRegister(
            MPU6050_ADDRESS,
            MPU6050_GYRO_CONFIG,
            0x00))
    {
        return false;
    }

    if (!i2cWriteRegister(
            MPU6050_ADDRESS,
            MPU6050_ACCEL_CONFIG,
            0x00))
    {
        return false;
    }

    return true;
}

///////////////////////////////////////////
// Update Sensor Data
//
// Reads all accelerometer, gyroscope, and
// temperature registers in a single I2C
// transaction and converts the raw values
// into engineering units.
///////////////////////////////////////////
void mpu6050Update(void)
{
    uint8_t buffer[14];

    // Read buffer
    if (!i2cReadRegisters(
            MPU6050_ADDRESS,
            MPU6050_ACCEL_XOUT_H,
            buffer,
            sizeof(buffer)))
    {
        return;
    }

    // Decode
    int16_t accelX = readS16BE(buffer, 0);
    int16_t accelY = readS16BE(buffer, 2);
    int16_t accelZ = readS16BE(buffer, 4);

    int16_t temp = readS16BE(buffer, 6);

    int16_t gyroX = readS16BE(buffer, 8);
    int16_t gyroY = readS16BE(buffer,10);
    int16_t gyroZ = readS16BE(buffer,12);

    sensorData.timestamp = millis();

    sensorData.accelX = accelX / ACCEL_SCALE_2G;
    sensorData.accelY = accelY / ACCEL_SCALE_2G;
    sensorData.accelZ = accelZ / ACCEL_SCALE_2G;

    // Average frames
    sensorData.gyroX = (gyroX / GYRO_SCALE_250DPS) - gyroOffsetX;
    sensorData.gyroY = (gyroY / GYRO_SCALE_250DPS) - gyroOffsetY;
    sensorData.gyroZ = (gyroZ / GYRO_SCALE_250DPS) - gyroOffsetZ;

    sensorData.temperature =
        (temp / 340.0f) + 36.53f;

    Serial.printf(
        "Accel (g): %7.3f %7.3f %7.3f\n",
        sensorData.accelX,
        sensorData.accelY,
        sensorData.accelZ);

    Serial.printf(
        "Gyro (dps): %7.3f %7.3f %7.3f\n",
        sensorData.gyroX,
        sensorData.gyroY,
        sensorData.gyroZ);

    Serial.printf(
        "Temp (C): %.2f\n",
        sensorData.temperature);

    Serial.printf(
        "Time: %lu ms\n\n",
        sensorData.timestamp);

        delay(1000);
}

///////////////////////////////////////////
// Calibrate MPU6050
//
// Measures the gyroscope bias while the
// sensor is stationary and stores the
// average offsets for each axis.
//
// The sensor must remain still during
// calibration to obtain accurate results.
///////////////////////////////////////////
bool mpu6050Calibrate(void)
{
    Serial.println();
    Serial.println("Calibrating MPU6050...");
    Serial.println("Keep the sensor still.");

    ///////////////////////////////////////
    // Clear Previous Offsets
    ///////////////////////////////////////
    gyroOffsetX = 0.0f;
    gyroOffsetY = 0.0f;
    gyroOffsetZ = 0.0f;

    ///////////////////////////////////////
    // Collect Gyroscope Samples
    ///////////////////////////////////////
    constexpr int SAMPLE_COUNT = 500;

    float sumX = 0.0f;
    float sumY = 0.0f;
    float sumZ = 0.0f;

    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        mpu6050Update();                    // Read the latest sensor values

        sumX += sensorData.gyroX;           // Accumulate X-axis samples
        sumY += sensorData.gyroY;           // Accumulate Y-axis samples
        sumZ += sensorData.gyroZ;           // Accumulate Z-axis samples

        delay(2);                           // Allow time between samples
    }

    ///////////////////////////////////////
    // Compute Average Offsets
    ///////////////////////////////////////
    gyroOffsetX = sumX / SAMPLE_COUNT;
    gyroOffsetY = sumY / SAMPLE_COUNT;
    gyroOffsetZ = sumZ / SAMPLE_COUNT;

    ///////////////////////////////////////
    // Report Calibration Results
    ///////////////////////////////////////
    Serial.println("Calibration Complete");

    Serial.printf("Offset X: %.3f\n", gyroOffsetX);
    Serial.printf("Offset Y: %.3f\n", gyroOffsetY);
    Serial.printf("Offset Z: %.3f\n", gyroOffsetZ);

    return true;
}

///////////////////////////////////////////
// Get Latest Sensor Data
//
// Returns a pointer to the most recently
// updated sensor readings.
//
///////////////////////////////////////////
const Mpu6050Data *mpu6050GetData(void)
{
    return &sensorData;
}
