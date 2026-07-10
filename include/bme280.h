#ifndef BME280_H
#define BME280_H

#include <Arduino.h>

///////////////////////////////////////////
// Calibration Data
//
// Factory-programmed calibration
// coefficients read from the BME280.
// Used to compensate the raw ADC
// measurements.
///////////////////////////////////////////
struct Bme280Calibration
{
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;

    uint8_t  dig_H1;
    int16_t  dig_H2;
    uint8_t  dig_H3;
    int16_t  dig_H4;
    int16_t  dig_H5;
    int8_t   dig_H6;
};

///////////////////////////////////////////
// Public Interface
///////////////////////////////////////////
bool bme280Init(void);

bool bme280ReadChipID(uint8_t *id);

void bme280Update(void);

float bme280GetTemperature(void);

float bme280GetPressure(void);

float bme280GetHumidity(void);

#endif