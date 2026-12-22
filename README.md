# Robot Explorer — IoT Robotic Car

A Wi-Fi-controlled mobile robot for remote environmental monitoring, developed during the Internet of Things Laboratory course at Iscte – Instituto Universitário de Lisboa (2024–2025). The original prototype connects an Arduino GIGA R1 WiFi to a Node-RED dashboard and MongoDB through MQTT.

<p align="center">
  <img src="docs/robot-explorer-front.jpg" alt="Assembled Robot Explorer, front view" width="270">
  <img src="docs/robot-explorer-side.jpg" alt="Assembled Robot Explorer, side view" width="270">
  <img src="docs/robot-explorer-top.jpg" alt="Robot Explorer electronics, top view" width="270">
</p>

*Original photographs of the assembled robot, recovered from the project report.*

## Features

- Remote directional control, motor speed adjustment, two predefined movement sequences and custom movement commands.
- Environmental monitoring: temperature, humidity, light, water detection and air quality.
- Front and rear ultrasonic distance sensing and magnetometer-derived readings.
- Local LED and buzzer indicators, including proximity and low-light logic.
- Periodic MQTT telemetry, MongoDB data storage, live gauges, historical charts and command logs.
- Custom 3D-printed mounting components and sensor bumpers.

## Architecture

```mermaid
flowchart LR
    Operator[Operator] <--> NR[Node-RED dashboard / flows]
    NR <-->|MQTT| Broker[MQTT broker]
    NR <-->|Insert and query| DB[(MongoDB)]
    Broker <-->|Wi-Fi / MQTT| MCU[Arduino GIGA R1 WiFi]
    Sensors[Environmental and distance sensors] --> MCU
    MCU -->|I2C| Motors[Motor driver and TT motors]
    MCU --> Indicators[LEDs and buzzer]
```

The firmware publishes sensor values approximately every ten seconds. The original Node-RED flows transform MQTT readings into timestamped records, store them in MongoDB, and query the database for current values and 1-hour or 12-hour charts. Commands travel in the opposite direction through MQTT.

## Original dashboard

![Original Node-RED control centre with directional commands, speed control and switches](docs/dashboard-controls.png)

The historical interface includes pages for [motion-related telemetry](docs/dashboard-motion.jpg) and [environmental telemetry](docs/dashboard-atmosphere.jpg). The recovered export also contains a GuardBot page for the additional gas channel. The screenshots show the original implementation, not a newly deployed dashboard. See [Dashboard and MQTT interface](docs/DASHBOARD.md) and [Node-RED setup](dashboard/README.md).

## Repository structure

| Path | Description |
| --- | --- |
| [Firmware](firmware/robotic_car/robotic_car.ino) | Recovered Arduino sketch |
| [Configuration template](firmware/robotic_car/secrets.example.h) | Local Wi-Fi and MQTT configuration |
| [Hardware](hardware/) | Recovered STL models for the front and rear bumpers |
| [Hardware notes](docs/HARDWARE.md) | Report-based bill of materials, pin references and build limitations |
| [Node-RED flow export](dashboard/flows.json) | Recovered 398-node dashboard and MongoDB integration, sanitized for local setup |
| [Dashboard setup](dashboard/README.md) | Import, configure and verify the flows |
| [Dashboard documentation](docs/DASHBOARD.md) | Data flow, MQTT contract and original dashboard screenshots |
| [Chassis prototype](docs/chassis-prototype.jpg) | Earlier mechanical prototype photograph |

## Development setup

1. Open the `firmware/robotic_car` sketch folder in Arduino IDE and select Arduino GIGA R1 WiFi.
2. Install compatible libraries for the sketch: ArduinoMqttClient, DHT22, Digital_Light_TSL2561, rgb_lcd and BMM150, alongside the board's WiFi and Wire libraries. The original dependency and board-package versions were not recovered.
3. Copy `secrets.example.h` to `secrets.h`. Configure an isolated lab network and private authenticated MQTT broker, with a unique topic prefix. Never commit `secrets.h`.
4. Compile before connecting hardware. Verify sensor voltage compatibility, motor supply, wiring and physical motor power isolation. Test with the wheels lifted.
5. Import the recovered [Node-RED flow export](dashboard/flows.json) into a separate test instance. Follow the [dashboard setup guide](dashboard/README.md) to configure the private MQTT broker and MongoDB before enabling the flows.

## Verification and archive status

Run `node dashboard/test-flows.js` from the repository root to validate the exported flows offline. The check covers node references, MQTT topics, connection defaults and sample transformations.

This is a historical academic prototype, not production robot-control software. MQTT uses a non-TLS Wi-Fi client. The sketch lacks production-grade command authorization, a verified connection-loss fail-safe, and validated collision avoidance. Do not expose it to a public broker or operate it unattended. Dashboard labels for speed and inclination represent magnetometer-derived angles in the recovered firmware, not independently validated speed or inclination measurements.

| Artifact | Status |
| --- | --- |
| Firmware and configuration template | Recovered; credentials removed |
| Front and rear bumper STL models | Recovered; binary STL structure checked |
| Assembled robot photographs | Recovered from final report |
| Original dashboard screenshots | Recovered from final report |
| Original Node-RED flow export | Recovered; credentials removed; static checks passed |
| Power-bank platform STL | Not yet recovered |
| Firmware build and physical retest | Not performed for this archive |
| Dashboard runtime and end-to-end test | Not performed for this archive |

The connection configuration and MQTT namespace were separated from the original sketch for this archive; motor-control logic was not otherwise redesigned. The Node-RED export retains its original layout and wiring, with private configuration defaults and a small empty-database guard in 12 functions. All 398 node IDs and references, 22 MQTT topics and 100 function-node syntax checks passed. The screenshots retain the original interface and Portuguese labels. No new runtime results are asserted.

## Credits

Internet of Things Laboratory — Iscte, Group 2, 2024–2025.

- Guilherme Gregório Mendes
- Pedro Afonso Santana
- Rafael André Silva
- Tiago Miguel Felício

Source: the group's final *Robot Explorer* report (architecture, hardware and dashboard sections). The recovered firmware filename refers to Group 8, but the original embedded MQTT namespace and the final report both identify Group 2. Individual contributions are not inferred. This portfolio archive is maintained by Guilherme Mendes; no new reuse license is asserted.
