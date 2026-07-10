///////////////////////////////////////////
// I2C Driver
//
// Provides a simple interface for
// communicating with I2C devices.
///////////////////////////////////////////
#include <Arduino.h>
#include <Wire.h>

#include "i2cmodule.h"

///////////////////////////////////////////
// I2C Pin Assignments
///////////////////////////////////////////
constexpr  uint8_t SDA_PIN = 18;
constexpr  uint8_t SCL_PIN = 17;

const uint32_t I2C_CLOCK = 400000;

///////////////////////////////////////////
// Initialize I2C
///////////////////////////////////////////
void i2cInit()
{
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(I2C_CLOCK);
}

///////////////////////////////////////////
// Write Data to an I2C Device
//
// Sends one or more bytes to the specified
// I2C slave device.
///////////////////////////////////////////
bool i2cWrite(
    uint8_t address,
    const uint8_t *data,
    size_t length)
{
    Wire.beginTransmission(address);            // Begin transmission to the slave device

    Wire.write(data, length);                   // Send the data buffer

    return (Wire.endTransmission() == 0);       // End the transmission
}
///////////////////////////////////////////
// Read Data from an I2C Device
//
// Reads one or more bytes from the
// specified I2C slave device.
///////////////////////////////////////////
bool i2cRead(
    uint8_t address,
    uint8_t *data,
    size_t length)
{
    Wire.requestFrom(address, length);          // Request bytes from the slave device

    for (size_t i = 0; i < length; i++)         // Read each byte into the buffer
    {
        if (Wire.available())
        {
            data[i] = Wire.read();
        }
        else
        {
            return false;
        }
    }

    return true;
}

///////////////////////////////////////////
// Write a Device Register
//
// Writes a single byte to a register
// within an I2C slave device.
///////////////////////////////////////////
bool i2cWriteRegister(
    uint8_t address,
    uint8_t reg,
    uint8_t value)
{
    uint8_t txbuffer[2];

    txbuffer[0] = reg;                              // First byte is the register address.
    txbuffer[1] = value;                            // Second byte is the value to write.

    return i2cWrite(address, txbuffer, 2);
}

///////////////////////////////////////////
// Read a Device Register
//
// Reads a single byte from a register
// within an I2C slave device.
///////////////////////////////////////////
bool i2cReadRegister(
    uint8_t address,
    uint8_t reg,
    uint8_t *value)
{
    uint8_t rxbuffer[1];

    Wire.beginTransmission(address);                // Select the register to read
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)           // Send the register address without releasing the bus
    {
        return false;
    }

    Wire.requestFrom(address, (uint8_t)1);          // Request one byte from the device

    if (Wire.available())
    {
        *value = Wire.read();
        return true;
    }

    return false;
}

///////////////////////////////////////////
// Scan I2C Bus
//
// Scans all valid I2C addresses and
// reports any responding devices.
///////////////////////////////////////////
void i2cScan()
{
    Serial.println("Scanning I2C bus...");

    uint8_t devicesFound = 0;

    for (uint8_t address = 1; address < 127; address++)         // Test every valid 7-bit I2C address
    {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0)                        // A return value of 0 indicates
        {                                                       // the device acknowledged the address.
            Serial.print("Found device at address 0x");         

            if (address < 16)                                   // Print a leading zero for
            {                                                   // single-digit hexadecimal values.
                Serial.print('0');
            }

            Serial.println(address, HEX);

            devicesFound++;
        }
    }

    Serial.println();

    Serial.print("Scan complete. ");

    Serial.print(devicesFound);

    Serial.println(" device(s) found.");

}

///////////////////////////////////////////
// Read Multiple Device Registers
//
// Reads a sequence of registers beginning
// at the specified register address.
///////////////////////////////////////////
bool i2cReadRegisters(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    size_t length)
{
    Wire.beginTransmission(address);

    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    Wire.requestFrom(address, (uint8_t)length);

    for (size_t i = 0; i < length; i++)
    {
        if (!Wire.available())
        {
            return false;
        }

        buffer[i] = Wire.read();
    }

    return true;
}

///////////////////////////////////////////
// Write Multiple Device Registers
//
// Writes a sequence of bytes beginning
// at the specified register address.
///////////////////////////////////////////
bool i2cWriteRegisters(
    uint8_t address,
    uint8_t reg,
    const uint8_t *buffer,
    size_t length)
{
    Wire.beginTransmission(address);                   

    Wire.write(reg);                                // Write all bytes

    Wire.write(buffer, length);                     // Write all bytes

    int result = Wire.endTransmission();

Serial.print("endTransmission = ");
Serial.println(result);

return (result == 0);
}


