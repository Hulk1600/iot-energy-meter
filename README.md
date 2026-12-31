# iot-energy-meter

This is a home energy meter project using an ESP32 and a PZEM-004T module. The idea is to see live voltage, current and power use at home instead of waiting for the monthly bill.

**Live dashboard (demo data): https://hulk1600.github.io/iot-energy-meter/** It is demo data until the real hardware is connected.

## What I used

- ESP32 development board
- PZEM-004T AC measurement module with current transformer
- SSD1306 OLED display (I2C, 128x64)
- 5 V supply for the ESP32

## How it works

The PZEM-004T measures the AC line and gives voltage, current, power, energy, frequency and power factor. The ESP32 reads these values every couple of seconds (`main.ino`), shows them on the OLED, and also serves a simple web page on the local network that refreshes by itself.

On the low-voltage side, the PZEM TX/RX connect to the ESP32 UART pins (GPIO16/GPIO17 in the sketch), and the OLED connects over I2C.

## Circuit diagram

```mermaid
flowchart LR
    AC["AC mains"] --> PZEM["PZEM-004T<br/>CT clamp on live wire"]
    PZEM -->|"UART: TX to GPIO16, RX from GPIO17"| ESP["ESP32"]
    ESP -->|"Wi-Fi"| WEB["Web dashboard"]
    ESP -.-> OLED["OLED (planned, not in code yet)"]
```

### Wiring

| From | To | Notes |
| --- | --- | --- |
| AC mains (live wire) | PZEM-004T CT clamp | Clamp around the live wire only |
| PZEM-004T TX | ESP32 GPIO16 | UART receive on the ESP32 |
| PZEM-004T RX | ESP32 GPIO17 | UART transmit from the ESP32 |
| PZEM-004T 5V | ESP32 5V | Low-voltage supply |
| PZEM-004T GND | ESP32 GND | Common ground |

The OLED display is planned, but it is not in `main.ino` yet, so it is not included in the wiring table above.

> **Safety warning:** Mains voltage can kill. This diagram is an illustration only, not a wiring guide. Do not wire the mains side unless you are trained and supervised by someone experienced. Use a proper enclosure and a fuse, and keep the mains side isolated from the low-voltage side.

## Safety

The PZEM-004T connects to mains voltage, which can kill. The wiring here is only an illustration. Do not build or wire this unless you know what you are doing, and get it checked by someone experienced.

## Current status

This is a first version. The firmware reads the module and shows a basic dashboard. I still want to add logging of readings, a daily/monthly kWh total with an estimated bill, and a proper enclosure.

## Limitations

I have not calibrated it against a reference meter, so I cannot say how accurate the readings are. It also has no data storage yet, so readings are lost when it restarts.


## Simulation

You can run a browser simulation of the display logic here: [IoT Energy Meter - ESP32 OLED Simulation (Mock PZEM Data) on Wokwi](https://wokwi.com/projects/484911476934189057)

![Wokwi simulation circuit: ESP32 with SSD1306 OLED](https://thumbs.wokwi.com/projects/484911476934189057/thumbnail.jpg)

The simulation uses an ESP32 DevKit with an SSD1306 OLED over I2C (SDA = GPIO21, SCL = GPIO22). Every 2 seconds it shows mock voltage (around 220 V), current, power (voltage x current) and accumulated energy in kWh on both the OLED and the serial monitor.

> **Honest note:** Wokwi does not have a PZEM-004T module, so the sensor values in this simulation are mock/simulated data generated in code - they are not real measurements. This only demonstrates the display and calculation logic. On real hardware, the values must come from an actual PZEM-004T module.
