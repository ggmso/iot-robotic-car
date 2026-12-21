# Dashboard and MQTT interface

The original Node-RED dashboard connected the robot's telemetry and movement commands through an MQTT broker. It used the `node-red-contrib-mongodb4` palette for MongoDB storage and retrieval.

## Original interface

### Control centre

![Original controls](dashboard-controls.png)

The historical dashboard includes directional buttons, two predefined patterns, a movement-message field, motor speed, LEDs and buzzer, plus chart-window switches and a command log.

### Motion-related data

![Original motion telemetry dashboard](dashboard-motion.jpg)

Distance readings and magnetic angle-derived values with gauges, charts and a log. The original labels for velocity and inclination do not establish that these quantities were physically validated.

### Environmental data

![Original environmental telemetry dashboard](dashboard-atmosphere.jpg)

Temperature, humidity, light, air quality and rain detection with current values, charts and a reading log.

## Data flow

1. The firmware publishes readings at nominal ten-second intervals.
2. Node-RED subscribes to the sensor topics and creates timestamped objects containing type and value.
3. The MongoDB integration stores these objects. The historical dashboard queries current values and chart history on five-second triggers, with selectable one-hour or twelve-hour windows.
4. The dashboard publishes operator actions to the robot's subscribed command topics and records them in a command log.

## MQTT message contract

The tables below describe the recovered firmware, using the configured `MQTT_TOPIC_PREFIX` plus each suffix. The original course broker and namespace are not used in the sanitized configuration. Use only a private authenticated broker in an isolated test environment.

| Telemetry topic suffix | Value |
| --- | --- |
| `/Temperatura` | Temperature |
| `/Humidade` | Relative humidity |
| `/DistanciaF`, `/DistanciaT` | Front and rear distance |
| `/Luz/Ambiente`, `/Luz/IR`, `/Luz/Exposicao` | Visible, infrared and full-spectrum light readings |
| `/Chuva` | Raw digital water-sensor state (historical dashboard inverted it) |
| `/Ar` | Raw analog air-quality reading |
| `/Velocidade`, `/Inclinacao` | Magnetometer-derived angles, not validated velocity or inclination |
| `/Gas` | Additional analog gas reading |

| Command topic suffix | Payload interpreted by firmware |
| --- | --- |
| `/RX/Forward` | `UP` |
| `/RX/Backwards` | `DOWN` |
| `/RX/Left` | `LEFT` |
| `/RX/Right` | `RIGHT` |
| `/RX/MOV1`, `/RX/MOV2` | `MOV1`, `MOV2` |
| `/RX/MOV_MSG` | `Mov_<sequence>_MSG` (original dashboard wrapper; sequence uses W/A/S/D) |
| `/RX/Motor` | Integer parsed from text |
| `/RX/Led` | `true` or `false` |
| `/RX/Buzzer` | `buzzer_node` |

These are historical interface details, not a validated control API. The firmware does not consistently validate commands or clamp external input, and the buzzer payload is checked independently of its topic. Do not use the interface on a public or production network.

## Reproducibility

The original Node-RED JSON export is now available in [dashboard/flows.json](../dashboard/flows.json), including the GuardBot page for additional gas telemetry. The archive removes original connection material and credentials, disables flows until local configuration is complete, and adds guards for empty database results. See the [setup guide](../dashboard/README.md) for palette requirements and local configuration. Exact historical package versions were not recovered. Static checks passed; running the dashboard, database and robot together remains unverified.

Source: original *Robot Explorer* report, printed pages 7–10, and the recovered sketch. Screenshots are extracted from that report and show historical data.
