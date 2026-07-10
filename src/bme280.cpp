///////////////////////////////////////////
// BME280 Driver
//
// Provides an interface for initializing,
// configuring, and reading temperature,
// pressure, and humidity data from the
// Bosch BME280 environmental sensor.
///////////////////////////////////////////
#include <Arduino.h>

#include "bme280.h"

#include "i2cmodule.h"

///////////////////////////////////////////
// BME280 I2C Address
///////////////////////////////////////////
constexpr uint8_t BME280_ADDRESS = 0x76;

///////////////////////////////////////////
// BME280 Register Addresses
///////////////////////////////////////////
constexpr uint8_t BME280_CHIP_ID = 0xD0;

constexpr uint8_t BME280_CTRL_HUM  = 0xF2;
constexpr uint8_t BME280_STATUS    = 0xF3;
constexpr uint8_t BME280_CTRL_MEAS = 0xF4;
constexpr uint8_t BME280_CONFIG    = 0xF5;

///////////////////////////////////////////
// Private Data
///////////////////////////////////////////
static Bme280Calibration calibration;

static float compensateTemperature(uint32_t adcTemperature);
static float compensatePressure(uint32_t adcPressure);
static float compensateHumidity(uint16_t adcHumidity);

// Intermediate temperature compensation
// value used by pressure and humidity
// calculations.
static int32_t tFine;

// Cached sensor values
static float temperature = 0.0f;
static float pressure    = 0.0f;
static float humidity    = 0.0f;

///////////////////////////////////////////
// Read Unsigned 16-Bit Value
//
// Reads a little-endian unsigned 16-bit
// value from the supplied buffer.
///////////////////////////////////////////
static uint16_t readU16(
    const uint8_t *buffer,
    int index)
{
    return (uint16_t)buffer[index] |
           ((uint16_t)buffer[index + 1] << 8);
}

///////////////////////////////////////////
// Read Signed 16-Bit Value
//
// Reads a little-endian signed 16-bit
// value from the supplied buffer.
///////////////////////////////////////////
static int16_t readS16(
    const uint8_t *buffer,
    int index)
{
    return (int16_t)readU16(buffer, index);
}

///////////////////////////////////////////
// Read 20-Bit ADC Value
//
// Extracts a 20-bit ADC measurement from
// three consecutive sensor registers.
///////////////////////////////////////////
static uint32_t read20Bit(
    const uint8_t *buffer,
    int index)
{
    return ((uint32_t)buffer[index]     << 12) |
           ((uint32_t)buffer[index + 1] << 4)  |
           ((uint32_t)buffer[index + 2] >> 4);
}

///////////////////////////////////////////
// Initialize BME280
//
// Reads the factory calibration data and
// configures the sensor operating mode,
// oversampling settings, and filter.
///////////////////////////////////////////
bool bme280Init(void)
{
    uint8_t buffer[24];

    if (!i2cReadRegisters(
            BME280_ADDRESS,
            0x88,
            buffer,
            sizeof(buffer)))
    {
        return false;
    }
    ///////////////////////////////////////////
    // Read Temperature and Pressure
    // Calibration Data
    ///////////////////////////////////////////
    calibration.dig_T1 = readU16(buffer, 0);
    calibration.dig_T2 = readS16(buffer, 2);
    calibration.dig_T3 = readS16(buffer, 4);

    calibration.dig_P1 = readU16(buffer, 6);
    calibration.dig_P2 = readS16(buffer, 8);
    calibration.dig_P3 = readS16(buffer, 10);
    calibration.dig_P4 = readS16(buffer, 12);
    calibration.dig_P5 = readS16(buffer, 14);
    calibration.dig_P6 = readS16(buffer, 16);
    calibration.dig_P7 = readS16(buffer, 18);
    calibration.dig_P8 = readS16(buffer, 20);
    calibration.dig_P9 = readS16(buffer, 22);

    ///////////////////////////////////////////
    // Configure Sensor
    ///////////////////////////////////////////    
    // Humidity oversampling ×1
    i2cWriteRegister(
        BME280_ADDRESS,
        BME280_CTRL_HUM,
        0x01);

    // Temperature ×1
    // Pressure ×1
    // Normal mode
    i2cWriteRegister(
        BME280_ADDRESS,
        BME280_CTRL_MEAS,
        0x27);

    // Standby 1000 ms
    // Filter off
    i2cWriteRegister(
        BME280_ADDRESS,
        BME280_CONFIG,
        0xA0);

    ///////////////////////////////////////////
    // Read Humidity Calibration Data
    ///////////////////////////////////////////
    uint8_t h1;

    uint8_t humidityBuffer[7];

    i2cReadRegister(
        BME280_ADDRESS,
        0xA1,
        &h1);

    i2cReadRegisters(
        BME280_ADDRESS,
        0xE1,
        humidityBuffer,
        7);

    calibration.dig_H1 = h1;

    calibration.dig_H2 =
        readS16(humidityBuffer, 0);

    calibration.dig_H3 =
        humidityBuffer[2];

    calibration.dig_H4 =
        (int16_t)((humidityBuffer[3] << 4) |
                (humidityBuffer[4] & 0x0F));

    calibration.dig_H5 =
        (int16_t)((humidityBuffer[5] << 4) |
                (humidityBuffer[4] >> 4));

    calibration.dig_H6 =
        (int8_t)humidityBuffer[6];

    return true;

}

///////////////////////////////////////////
// Read Chip ID
//
// Reads the device identification
// register to verify communication with
// the BME280.
///////////////////////////////////////////
bool bme280ReadChipID(uint8_t *id)
{
    return i2cReadRegister(
        BME280_ADDRESS,
        BME280_CHIP_ID,
        id);
}

///////////////////////////////////////////
// Update Sensor Data
//
// Reads the raw ADC measurements and
// converts them into compensated
// temperature, pressure, and humidity
// values.
///////////////////////////////////////////
void bme280Update(void)
{
    uint8_t buffer[8];

    if (!i2cReadRegisters(
            BME280_ADDRESS,
            0xF7,
            buffer,
            sizeof(buffer)))
    {
        return;
    }

    ///////////////////////////////////////////
    // Read Raw ADC Measurements
    ///////////////////////////////////////////
    uint32_t adcPressure = read20Bit(buffer, 0);

    uint32_t adcTemperature = read20Bit(buffer, 3);

    uint16_t adcHumidity =
        ((uint16_t)buffer[6] << 8) |
        buffer[7];

    ///////////////////////////////////////////
    // Convert Raw Measurements
    ///////////////////////////////////////////    
    temperature = compensateTemperature(adcTemperature);
    pressure = compensatePressure(adcPressure);
    humidity = compensateHumidity(adcHumidity);

    // Serial.printf("Temperature: %.2f C\n", temperature);
    // Serial.printf("Pressure    : %.2f hPa\n", pressure);
    // Serial.printf("Humidity : %.2f %%\n", humidity);

}

///////////////////////////////////////////
// Compensate Temperature
//
// Converts the raw temperature ADC value
// into degrees Celsius using the factory
// calibration coefficients.
///////////////////////////////////////////
static float compensateTemperature(uint32_t adcTemperature)
{
    int32_t var1;
    int32_t var2;

    var1 =
        ((((int32_t)adcTemperature >> 3) -
        ((int32_t)calibration.dig_T1 << 1)) *
        ((int32_t)calibration.dig_T2)) >> 11;

    var2 =
        (((((int32_t)adcTemperature >> 4) -
        ((int32_t)calibration.dig_T1)) *
        (((int32_t)adcTemperature >> 4) -
        ((int32_t)calibration.dig_T1))) >> 12);

    var2 =
        (var2 *
        ((int32_t)calibration.dig_T3)) >> 14;

    tFine = var1 + var2;

    return (tFine * 5 + 128) / 256.0f / 100.0f;
}

///////////////////////////////////////////
// Compensate Pressure
//
// Converts the raw pressure ADC value
// into atmospheric pressure in hPa.
///////////////////////////////////////////
static float compensatePressure(uint32_t adcPressure)
{
    int64_t var1;
    int64_t var2;
    int64_t pressure;

    var1 = ((int64_t)tFine) - 128000;

    var2 = var1 * var1 * (int64_t)calibration.dig_P6;
    var2 = var2 + ((var1 * (int64_t)calibration.dig_P5) << 17);
    var2 = var2 + (((int64_t)calibration.dig_P4) << 35);

    var1 = ((var1 * var1 * (int64_t)calibration.dig_P3) >> 8) +
           ((var1 * (int64_t)calibration.dig_P2) << 12);

    var1 = (((((int64_t)1) << 47) + var1) *
            ((int64_t)calibration.dig_P1)) >> 33;

    if (var1 == 0)
    {
        return 0.0f;
    }

    pressure = 1048576 - adcPressure;

    pressure = (((pressure << 31) - var2) * 3125) / var1;

    var1 = (((int64_t)calibration.dig_P9) *
            (pressure >> 13) *
            (pressure >> 13)) >> 25;

    var2 = (((int64_t)calibration.dig_P8) *
            pressure) >> 19;

    pressure = ((pressure + var1 + var2) >> 8) +
               (((int64_t)calibration.dig_P7) << 4);

    return pressure / 25600.0f;
}

///////////////////////////////////////////
// Compensate Humidity
//
// Converts the raw humidity ADC value
// into relative humidity as a percentage.
///////////////////////////////////////////
static float compensateHumidity(uint16_t adcHumidity)
{
    float humidity;

    humidity =
        ((float)tFine) - 76800.0f;

    humidity =
        (adcHumidity -
        (((float)calibration.dig_H4) * 64.0f +
        ((float)calibration.dig_H5) / 16384.0f * humidity)) *

        (((float)calibration.dig_H2) / 65536.0f *

        (1.0f +
        ((float)calibration.dig_H6) / 67108864.0f * humidity *

        (1.0f +
        ((float)calibration.dig_H3) / 67108864.0f * humidity)));

    humidity =
        humidity *
        (1.0f -
        ((float)calibration.dig_H1) *
        humidity /
        524288.0f);

    if (humidity > 100.0f)
    {
        humidity = 100.0f;
    }
    else if (humidity < 0.0f)
    {
        humidity = 0.0f;
    }

    return humidity;
}

///////////////////////////////////////////
// Get Temperature
//
// Returns the most recently measured
// temperature in degrees Celsius.
///////////////////////////////////////////
float bme280GetTemperature(void)
{
    return temperature;
}

///////////////////////////////////////////
// Get Pressure
//
// Returns the most recently measured
// atmospheric pressure in hPa.
///////////////////////////////////////////
float bme280GetPressure(void)
{
    return pressure;
}

///////////////////////////////////////////
// Get Humidity
//
// Returns the most recently measured
// relative humidity as a percentage.
///////////////////////////////////////////
float bme280GetHumidity(void)
{
    return humidity;
}
