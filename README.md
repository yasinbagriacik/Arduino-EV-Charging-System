# Arduino EV DC Charging and Monitoring System

An educational Arduino-based DC charging and monitoring prototype designed to demonstrate charging control, electrical measurements, environmental monitoring, and energy tracking.

The project uses a power bank as a battery representation and a 5V DC charging line. It is a learning prototype, not a real electric vehicle charger.

## Features

- Manual charging start and stop control
- Relay-based charging line control
- Voltage, current, and power measurement with INA219
- Temperature and humidity monitoring with DHT11
- 16x2 I2C LCD with five information pages
- RGB LED charging status indication
- Buzzer notifications
- Session-based energy and capacity tracking (Wh / mAh)
- Cumulative energy and capacity tracking (Wh / mAh)
- EEPROM data storage
- Selectable initial battery SOC (25%, 50%, 75%, 100%)
- Estimated battery State of Charge (SOC) calculation
- Remaining energy calculation
- Average power calculation for more stable estimation
- Estimated remaining charging time display

## Hardware Components

- Arduino Uno
- INA219 voltage and current sensor
- DHT11 temperature and humidity sensor
- 16x2 I2C LCD (0x3F)
- 5V single-channel relay module
- KY-016 RGB LED module
- Push buttons
- Passive buzzer
- 5V power banks
- Connecting wires

## Circuit Diagram

The following diagram shows the hardware connections of the V1.1 prototype.

![Arduino EV Charging System V1.1 Wiring Diagram](Arduino_EV_Charging_System_V1_1_Wiring.png)

**Editable Fritzing Project:** [Download Fritzing File](Arduino_EV_Charging_System_V1_1_Wiring.fzz)

## LCD Display Pages

| Page | Information |
|---|---|
| 1 | Charging status, temperature, voltage, current |
| 2 | Humidity and instant power |
| 3 | Current session energy (Wh) and capacity (mAh) |
| 4 | Cumulative energy (Wh) and capacity (mAh) |
| 5 | Initial SOC selection / Estimated SOC and remaining charging time |

## Energy Tracking

The system maintains two separate measurement records:

**Session tracking**
- Resets when a new charging session starts.
- Retains the last session values when charging stops.

**Cumulative tracking**
- Adds the measurements from each charging session.
- Is stored in Arduino EEPROM.
- Is restored after an Arduino reset.

EEPROM data is saved when charging starts, when charging stops, and periodically during charging (every 60 seconds).

An unexpected reset may cause the measurements since the last EEPROM save to be lost.

## Pin Connections

| Component | Arduino Pin |
|---|---|
| DHT11 | D2 |
| Charging Button | D4 |
| Page Button | D5 |
| Buzzer | D6 |
| Relay | D8 |
| RGB Red | D9 |
| RGB Green | D10 |
| RGB Blue | D11 |
| INA219 SDA | A4 |
| INA219 SCL | A5 |
| LCD SDA | A4 |
| LCD SCL | A5 |

## Software Libraries

- Wire
- LiquidCrystal_I2C
- DHT
- Adafruit INA219
- EEPROM (Arduino built-in library)

## Versions

**V1.0**
- Initial working prototype.
- Manual charging control.
- Voltage, current, power, temperature, and humidity monitoring.
- LCD, RGB LED, relay, and buzzer integration.

**V1.1**
- Added session-based energy tracking (Wh and mAh).
- Added cumulative energy tracking (Wh and mAh).
- Added EEPROM data storage.
- Added four LCD information pages.
- Improved LCD information layout.

  ### V1.2

- Added selectable initial battery SOC (25%, 50%, 75%, 100%).
- Added estimated battery SOC calculation.
- Added remaining energy calculation.
- Added average power calculation for more stable time estimation.
- Added estimated remaining charging time to LCD page 5.

## Important Notes

- This project is an educational 5V DC prototype, not an actual EV charging station.
- INA219 measurements represent the electrical energy and capacity measured on the charging input line. They do not directly indicate the internal battery state of charge.
- The displayed energy and capacity values are measurement-based estimates.
- Use suitable wiring for the charging current and insulate exposed connections.
- Never connect a 9V supply directly to a 5V power bank input.
- The system starts in standby mode after an Arduino reset.
- SOC and remaining charging time are software estimates based on measured input energy, assumed battery capacity, and charging efficiency. They are not direct BMS measurements.

## Project Purpose

The purpose of this project is to demonstrate practical applications of microcontrollers, electrical measurement sensors, relay control, LCD interfaces, and basic energy monitoring.

Developed as an educational project in Control and Automation Technology.

