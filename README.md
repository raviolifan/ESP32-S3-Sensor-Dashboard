# ESP32-S3 Sensor Dashboard

A modular embedded firmware project for the **ESP32-S3** that combines multiple sensors into a real-time dashboard displayed on an **ST7789 TFT LCD**.

This project demonstrates low-level driver development, graphics programming, sensor interfacing, and modular embedded software architecture using **PlatformIO** and the **Arduino framework**.

---

## Features

- Modular SPI driver
- Modular I²C driver
- ST7789 LCD driver
- Graphics library
- DS3231 Real-Time Clock (RTC)
- BME280 Environmental Sensor
  - Temperature
  - Humidity
  - Pressure
- MPU6050 IMU
  - 3-axis Accelerometer
  - 3-axis Gyroscope
  - Temperature
  - Gyroscope calibration
- Real-time sensor dashboard

---

## Hardware

- ESP32-S3 Development Board
- ST7789 240×320 SPI TFT Display
- DS3231 RTC Module
- BME280 Environmental Sensor
- MPU6050 IMU
- Breadboard
- Jumper Wires

---

## Dashboard

The dashboard displays:

- Date
- Time
- Temperature
- Humidity
- Pressure
- Accelerometer (X, Y, Z)
- Gyroscope (X, Y, Z)

All sensor values are updated in real time.

---

### Requirements

- Visual Studio Code
- PlatformIO
- ESP32-S3 Development Board

---

## Future Improvements

- Roll and pitch estimation
- Complementary filter
- Artificial horizon display
- SD card data logging
- CAN Bus support
- Rotary encoder menu navigation
- Sensor history graphs
- Multi-page dashboard

---

## License

This project is licensed under the MIT License.
