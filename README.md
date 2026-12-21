# IoT Robotic Car

An academic group prototype developed at Iscte – Instituto Universitário de Lisboa. The car combines remote motion control, predefined movement sequences, environmental sensing, and mechanical prototyping.

![Chassis and 3D-printed bumper prototype](docs/chassis-prototype.jpg)

## Features

- Wi-Fi connectivity and MQTT-based telemetry and remote commands.
- Directional motor control and execution of predefined or user-supplied movement sequences.
- Front and rear distance sensing, temperature and humidity measurement, light sensing, water detection, air/gas sensing and magnetometer-derived measurements.
- Local LED and buzzer indicators; I²C communication with the motor controller.
- Two STL files for 3D-printed front and rear bumper components.

## Architecture

```mermaid
flowchart LR
    Controller[Remote controller] <-->|MQTT| Broker[Private lab broker]
    Broker <-->|Wi-Fi / MQTT| MCU[Arduino-compatible controller]
    Sensors[Environment and distance sensors] --> MCU
    MCU -->|I2C| Motors[Motor controller]
    MCU --> Indicators[LED and buzzer]
```

## Repository structure

| Path | Description |
| --- | --- |
| `firmware/robotic_car/robotic_car.ino` | Recovered academic firmware |
| `firmware/robotic_car/secrets.example.h` | Local Wi-Fi and MQTT configuration template |
| `hardware/front-bumper.stl` | Front bumper 3D model |
| `hardware/rear-bumper.stl` | Rear bumper 3D model |
| `docs/chassis-prototype.jpg` | Photograph of the chassis and bumper prototype |

## Development setup

The exact board and original library versions have not yet been identified from the recovered files. The sketch includes ArduinoMqttClient, WiFi, Wire, DHT22, Digital_Light_TSL2561, rgb_lcd and BMM150 libraries. Confirm the original board, pin assignments, motor driver and compatible libraries before attempting to compile.

1. Open the `firmware/robotic_car` sketch folder in Arduino IDE.
2. Copy `secrets.example.h` to `secrets.h` locally. Set the credentials for an isolated test network and a private authenticated broker; use a unique MQTT topic namespace. Do not commit `secrets.h`.
3. Install the original compatible board package and libraries, then compile before connecting any hardware.
4. Review the wiring, power supply and motor safety before running on a controlled test stand with wheels lifted and a physical way to disconnect motor power.

## Safety and verification

This is historical academic firmware rather than production robot control software. The original implementation uses MQTT over a non-TLS Wi-Fi client and does not provide production-grade command authorization, a reliable emergency stop on connection loss or obstacle avoidance. Do not expose it to a public broker or operate it unattended. Motor behavior and sensor calibration need validation on the original hardware. The connection configuration and topic namespace have been separated from the recovered sketch; no motor-control logic was otherwise redesigned.

The original local credentials were removed from the repository. The STL files were checked for valid binary triangle counts. Firmware compilation and physical tests have not been performed for this snapshot.

## Credits

Academic group project (original submission file: `Codigo_Funcional_Final_Grupo_8.ino`). Portfolio archive maintained by Guilherme Mendes. Individual contributions and group-member credits should be confirmed before public release; no new reuse license is asserted.
