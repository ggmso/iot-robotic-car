# Hardware

The final report documents a mobile robot constructed around an Arduino GIGA R1 WiFi. These are the components identified in the report, not a newly validated electrical design.

| Category | Component | Quantity |
| --- | --- | ---: |
| Controller | Arduino GIGA R1 WiFi | 1 |
| Motor controller | Grove I2C Motor Driver V1.3 | 1 |
| Power source | 10,000 mAh power bank | 1 |
| Motor | TT geared DC motor | 2 |
| Indicator | White LED | 2 |
| Indicator | KY-012 active buzzer | 1 |
| Temperature and humidity | DHT22 | 1 |
| Water detection | Grove Water Sensor V1.1 | 1 |
| Distance | HC-SR04 ultrasonic sensor (front and rear) | 2 |
| Light | Grove Digital Light Sensor (TSL2561) | 1 |
| Air quality | Grove Air Quality Sensor V1.3 | 1 |
| Magnetic field | Grove 3-Axis Digital Compass V2.0 | 1 |

The sketch additionally reads an analog gas channel; the report does not identify a separate gas-sensor model. No exact part is assumed. The compass-based telemetry should not be treated as calibrated speed or inclination.

## Mechanical design

Three custom 3D-printed parts were used:

- [Front bumper](../hardware/front-bumper.stl)
- [Rear bumper](../hardware/rear-bumper.stl)
- Platform supporting the power bank, Arduino and breadboard (original STL not recovered)

[Earlier chassis photograph](chassis-prototype.jpg) · [Final top view](robot-explorer-top.jpg) · [Final front view](robot-explorer-front.jpg) · [Final side view](robot-explorer-side.jpg)

## Firmware pin references

The following identifiers are transcribed from the recovered sketch, not from a verified wiring diagram:

| Signal | Sketch assignment |
| --- | --- |
| DHT22 data | D51 |
| Water sensor | D50 |
| Air sensor | A7 |
| Additional analog gas channel | A0 |
| Buzzer | D25 |
| LEDs | D31 |
| Front ultrasonic trigger / echo | D39 / D37 |
| Rear ultrasonic trigger / echo | D38 / D36 |
| Motor driver | I2C address 0x0F |

The firmware initializes both Wire and Wire1 interfaces. A complete electrical schematic, exact voltage adaptation, power distribution and physical wiring were not recovered. Verify all of these against the actual components before energizing hardware. Do not assume a sensor's output voltage is compatible with the GIGA's GPIO.

## Source

Original *Robot Explorer* final report, 2024–2025, printed pages 4–6 (architecture and hardware); recovered Arduino firmware. No new hardware build or electrical tests have been carried out.
