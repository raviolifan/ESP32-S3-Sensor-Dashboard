#ifndef I2CMODULE_H
#define I2CMODULE_H   

void i2cInit();

bool i2cWrite();
bool i2cRead();
bool i2cWriteRegister(
    uint8_t address,
    uint8_t reg,
    uint8_t value);
bool i2cReadRegister(
    uint8_t address,
    uint8_t reg,
    uint8_t *value);
void i2cScan();


bool i2cReadRegisters(
    uint8_t address,
    uint8_t reg,
    uint8_t *buffer,
    size_t length);

bool i2cWriteRegisters(
    uint8_t address,
    uint8_t reg,
    const uint8_t *buffer,
    size_t length);

    
#endif