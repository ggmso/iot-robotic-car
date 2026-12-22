# Node-RED dashboard

The original export was recovered in December 2026. All three archived copies were byte-identical. This sanitized copy preserves all 398 nodes and four editor tabs: Robot Explorer, Robot Explorer - Gráficos, GuardBot and Style.

## Import and configure

1. Use a separate Node-RED development instance. Install compatible versions of the classic `node-red-dashboard` palette, `node-red-node-ui-list` for the four `ui_list` widgets, and `node-red-contrib-mongodb4`. Exact original versions were not recovered; the classic dashboard is not the newer Dashboard 2 UI.
2. Import [flows.json](flows.json) through the editor's import option into that separate instance. The four editor tabs are deliberately disabled and the broker is configured not to connect automatically.
3. In the MQTT configuration node, replace the loopback address with your isolated authenticated broker and enter credentials locally. Change the 22 MQTT topics' `/your-unique-lab-robot` prefix to the same unique value used in the firmware's local `secrets.h`. Enable auto-connect only when ready.
4. Configure the MongoDB client for your own test database. Both URI and individual connection fields have been replaced with loopback examples for `robot_explorer`; the collection referenced by the original flow is `ExplorerDB`. Ensure the local database and credentials are correct. Do not commit any configured connection URI, credentials or local exports. Configure appropriate database permissions and transport security.
5. Start with only simulated telemetry on an isolated broker, enable the Robot Explorer, Robot Explorer - Gráficos and Style tabs, then deploy. Verify that readings appear in the database and charts, and check the dashboard's logs.
6. GuardBot is an additional page for the original `/Gas` firmware channel. Enable it only if the corresponding sensor and its readings have been verified; the final report did not document its exact sensor model. The captured report screenshots show the other three pages.
7. Test actual robot control only on a safe test stand with motor power isolation and wheels lifted. This is historical academic firmware, not a production or safety-rated system.

## Archive changes

- Removed the original MongoDB connection material (including embedded credentials), replaced the shared MQTT endpoint and namespace, and disabled the editor tabs and MQTT auto-connect until configured.
- Added an early return to 12 existing latest-value functions when a database query returns no records, avoiding errors on an empty test database. Original successful-result behavior, charts, controls and layout are unchanged.
- Preserved all original node identifiers, links, dashboard pages, styles and wiring.

## Checks

From this repository root, run `node dashboard/test-flows.js`. It validates the JSON, all node references, the required MQTT topic inventory, sanitized connection defaults, syntax of every function node and selected pure message transformations with sample data. This does not start Node-RED or connect to a real database or robot.

Known limitations: the latest-value functions use the last returned database object without explicitly sorting it; delivery order, payload types, calibration, library compatibility, database authentication, actual dashboard rendering and end-to-end operation require validation. The original component versions and full hardware wiring were not recovered. See [Dashboard and MQTT interface](../docs/DASHBOARD.md).
