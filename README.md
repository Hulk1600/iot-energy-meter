# iot-energy-meter

Home electricity use is invisible until the bill arrives; this meter shows live voltage, current, power and kWh so you can see what is actually consuming power.

## What it does

An IoT energy meter built around an ESP32 and a PZEM-004T AC measurement module. It reads live voltage (V), current (A), active power (W), energy (kWh), frequency and power factor, shows them on a small OLED, and serves a simple web dashboard on your local Wi-Fi network.

## Hardware

- ESP32 development board
- PZEM-004T AC voltage/current/power/energy measurement module (with current transformer)
- SSD1306 OLED display (I2C, 128x64)
- 5 V power supply for the ESP32
- Jumper wires, enclosure

## How it works

1. The PZEM-004T measures the AC line and reports voltage, current, power, energy, frequency and power factor over a UART (Modbus) link.
2. The ESP32 polls the module every couple of seconds (`main.ino`).
3. The latest readings are shown on the OLED and served as a simple auto-refreshing web page, so any phone or laptop on the same network can open the dashboard.

## Wiring note

> ⚠️ **Mains safety warning — illustration only.** The PZEM-004T connects to mains voltage, which can kill. This project is a learning scaffold, not a certified meter. Never wire mains circuits unless you are trained and supervised, keep mains and low-voltage sides isolated, use a proper enclosure and fuse, and never touch the circuit while it is energized. When in doubt, do not connect it to mains at all.

Illustrative connections (low-voltage side): PZEM TX/RX to ESP32 UART pins (GPIO16/GPIO17 in the sketch), OLED SDA/SCL to GPIO21/GPIO22, common ground, 5 V supply. The current transformer clamps around a single load conductor — see the module datasheet, and the safety warning above, before any mains connection.

## Status

v1 firmware scaffold — `main.ino` reads PZEM-004T values and serves a basic web dashboard. Next steps: OLED layout polish, kWh logging to flash/SD, cost estimation per unit tariff, and charts on the dashboard.
