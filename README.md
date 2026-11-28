# Arduino EV DC Charging & Monitoring System

An Arduino-based educational prototype designed to control and monitor a 5V DC charging process.

## Project Overview

This project simulates an electric vehicle charging system using a power bank as the battery. It provides manual charging control, real-time voltage and current monitoring, temperature monitoring, and visual and audible status notifications.

## Features

- Manual charging start and stop using push buttons
- Relay-based charging control
- Voltage, current, and power measurement using INA219
- Temperature and humidity monitoring using DHT11
- 16x2 I2C LCD display
- RGB LED charging status indicator
- Buzzer notifications
- Portable demonstration using power banks

## Hardware Components

- Arduino Uno
- INA219 voltage and current sensor
- 5V single-channel relay module
- DHT11 temperature and humidity sensor
- 16x2 I2C LCD
- KY-016 RGB LED module
- Push buttons
- Passive buzzer
- Power banks and USB cables

## Working Principle

The system uses a relay to control the positive charging line.

When the system is in standby mode, the relay keeps the charging circuit disconnected. Pressing the start button activates the relay and allows charging. Pressing the stop button disconnects the charging circuit.

The INA219 sensor measures voltage, current, and power during operation.

## Project Status

**Version 1.0 – Working Prototype**

- Manual charging control: Implemented
- Relay control: Implemented
- Voltage and current monitoring: Implemented
- LCD status display: Implemented
- Temperature and humidity monitoring: Implemented

## Future Improvements

- Automatic charging completion detection
- Temperature-based safety shutdown
- Charging data logging
- Charging progress estimation

## Disclaimer

This is a low-voltage educational prototype. It is not a commercial EV charger and is not intended for charging real electric vehicle batteries.

## License

MIT License

