///////////////////////////////////////////
// DS3231 RTC Driver
//
///////////////////////////////////////////

#include "rtc.h"

#include "i2cmodule.h"

///////////////////////////////////////////
// Constants
///////////////////////////////////////////

constexpr uint8_t RTC_ADDRESS = 0x68;



///////////////////////////////////////////
// Private Functions
///////////////////////////////////////////

static uint8_t bcdToDecimal(uint8_t value);
static uint8_t decimalToBcd(uint8_t value);

///////////////////////////////////////////
// Public Functions
///////////////////////////////////////////

void rtcInit(void)
{

}

bool rtcReadTime(RtcTime *time)
{
    uint8_t registers[7];

    if (!i2cReadRegisters(RTC_ADDRESS,
                          0x00,
                          registers,
                          sizeof(registers)))
    {
        return false;
    }

    time->seconds = bcdToDecimal(registers[0] & 0x7F);
    time->minutes = bcdToDecimal(registers[1] & 0x7F);
    time->hours   = bcdToDecimal(registers[2] & 0x3F);
    time->dayOfWeek = bcdToDecimal(registers[3] & 0x3F);
    time->day     = bcdToDecimal(registers[4] & 0x3F);
    time->month   = bcdToDecimal(registers[5] & 0x1F);
    time->year    = 2000 + bcdToDecimal(registers[6]);

    return true;
}

bool rtcSetTime(const RtcTime *time)
{
    uint8_t registers[7];

    registers[0] = decimalToBcd(time->seconds);
    registers[1] = decimalToBcd(time->minutes);
    registers[2] = decimalToBcd(time->hours);      // 24-hour mode
    registers[3] = decimalToBcd(time->dayOfWeek);                // Day of week
    registers[4] = decimalToBcd(time->day);
    registers[5] = decimalToBcd(time->month);
    registers[6] = decimalToBcd(time->year % 100);

    return i2cWriteRegisters(
        RTC_ADDRESS,
        0x00,
        registers,
        sizeof(registers));
}

///////////////////////////////////////////
// Private Functions
///////////////////////////////////////////

static uint8_t bcdToDecimal(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

static uint8_t decimalToBcd(uint8_t value)
{
    return ((value / 10) << 4) | (value % 10);
}