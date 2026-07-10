#ifndef RTC_H
#define RTC_H

#include <Arduino.h>

///////////////////////////////////////////
// Data Types
///////////////////////////////////////////

struct RtcTime
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;

    uint8_t dayOfWeek;

    uint8_t day;
    uint8_t month;

    uint16_t year;
};

///////////////////////////////////////////
// Public Interface
///////////////////////////////////////////

void rtcInit(void);

bool rtcReadTime(RtcTime *time);

bool rtcSetTime(const RtcTime *time);

#endif