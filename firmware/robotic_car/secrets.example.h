#pragma once

// Copy to secrets.h locally and replace the placeholders.
// Never commit the configured secrets.h.
char ssid[] = "YOUR_LAB_WIFI";
char pass[] = "YOUR_WIFI_PASSWORD";
const char mqtt_broker[] = "YOUR_PRIVATE_MQTT_BROKER";
int port = 1883;
const char* mqtt_user = "YOUR_MQTT_USERNAME";
const char* mqtt_password = "YOUR_MQTT_PASSWORD";
#define MQTT_TOPIC_PREFIX "/your-unique-lab-robot"
