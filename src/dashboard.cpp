///////////////////////////////////////////
// Dashboard
///////////////////////////////////////////
#include <Arduino.h>

#include "dashboard.h"
#include "graphics.h"
#include "lcd.h"
#include "rtc.h"
#include "bme280.h"


///////////////////////////////////////////
// Position Variables
///////////////////////////////////////////
constexpr int LEFT_MARGIN = 10;

constexpr int HEADER_Y = 8;

constexpr int DATE_Y = 35;
constexpr int TIME_Y = 50;

constexpr int DIVIDER1_Y = 70;

constexpr int ENV_TITLE_Y = 80;
constexpr int TEMP_Y = 100;
constexpr int HUM_Y = 115;
constexpr int PRESS_Y = 130;

constexpr int LABEL_X = 10;
constexpr int VALUE_X = 55;

///////////////////////////////////////////
// Initialize Dashboard
///////////////////////////////////////////
void dashboardInit(void)
{
    lcdFillScreen(LCD_BLACK);

    graphicsPrint(LEFT_MARGIN, HEADER_Y, "Embedded System Monitor", LCD_WHITE, LCD_BLACK);

    graphicsDrawLine(0, DIVIDER1_Y, LCD_WIDTH - 1, DIVIDER1_Y, LCD_WHITE);

    graphicsPrint(LEFT_MARGIN, DATE_Y, "Date:", LCD_WHITE, LCD_BLACK);
    graphicsPrint(LEFT_MARGIN, TIME_Y, "Time:", LCD_WHITE, LCD_BLACK);

    graphicsPrint(LEFT_MARGIN, ENV_TITLE_Y, "Environment", LCD_WHITE, LCD_BLACK);

    graphicsPrint(LEFT_MARGIN, TEMP_Y,  "Temp:", LCD_WHITE, LCD_BLACK);
    graphicsPrint(LEFT_MARGIN, HUM_Y,   "Humid:", LCD_WHITE, LCD_BLACK);
    graphicsPrint(LEFT_MARGIN, PRESS_Y, "Press:", LCD_WHITE, LCD_BLACK);
}


///////////////////////////////////////////
// dashboardUpdate
//
// Update screen data
///////////////////////////////////////////   
void dashboardUpdate(void)
{
    RtcTime time;

    if (!rtcReadTime(&time))
    {
        return;
    }

    ///////////////////////////////////////////
    // Time
    ///////////////////////////////////////////    
    char buffer[32];
    sprintf(
        buffer,
        "%02d:%02d:%02d",
        time.hours,
        time.minutes,
        time.seconds);

    graphicsPrint(
        VALUE_X,
        TIME_Y,
        buffer,
        LCD_WHITE,
        LCD_BLACK);

    ///////////////////////////////////////////
    // Date
    ///////////////////////////////////////////    
    sprintf(
        buffer,
        "%04d-%02d-%02d",
        time.year,
        time.month,
        time.day);

    graphicsPrint(
        VALUE_X,
        DATE_Y,
        buffer,
        LCD_WHITE,
        LCD_BLACK);

    ///////////////////////////////////////////
    // Temperature
    ///////////////////////////////////////////
    sprintf(
        buffer,
        "%.1f C",
        bme280GetTemperature());

    graphicsPrint(
        VALUE_X,
        TEMP_Y,
        buffer,
        LCD_WHITE,
        LCD_BLACK);

    ///////////////////////////////////////////
    // Humidity
    ///////////////////////////////////////////
    sprintf(
        buffer,
        "%.1f %%",
        bme280GetHumidity());

    graphicsPrint(
        VALUE_X,
        HUM_Y,
        buffer,
        LCD_WHITE,
        LCD_BLACK);

    ///////////////////////////////////////////
    // Pressure
    ///////////////////////////////////////////
    sprintf(
        buffer,
        "%.1f hPa",
        bme280GetPressure());

    graphicsPrint(
        VALUE_X,
        PRESS_Y,
        buffer,
        LCD_WHITE,
        LCD_BLACK);
}
