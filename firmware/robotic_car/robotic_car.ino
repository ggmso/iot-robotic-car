#include <ArduinoMqttClient.h>
#include <WiFi.h>  //#include <WiFiNINA.h>
#include <Wire.h>
#include <DHT22.h>
#include "Digital_Light_TSL2561.h"
#include "rgb_lcd.h"
#include "bmm150.h"
#include "bmm150_defs.h"

// Define Pin & I/O pin
#define pinDATA 51
#define WATER_SENSOR 50
#define AIR_SENSOR A7
#define Gas_Sensor A0

#define I2C_ADDRESS 0x0f

#define MAX_MOTOR_SPEED 255

int buzzerPin = 25;
int ledPin = 31;

rgb_lcd lcd;
DHT22 dht22(pinDATA);
BMM150 bmm = BMM150();

// Local credentials and an isolated MQTT broker are configured in secrets.h.
#include "secrets.h"

// MQTT topics
const char topic_1[] = MQTT_TOPIC_PREFIX "/Temperatura";
const char topic_2[] = MQTT_TOPIC_PREFIX "/Humidade";
const char topic_3[] = MQTT_TOPIC_PREFIX "/Luz";
const char topic_4[] = MQTT_TOPIC_PREFIX "/DistanciaF";
const char topic_5[] = MQTT_TOPIC_PREFIX "/DistanciaT";
const char topic_6[] = MQTT_TOPIC_PREFIX "/RX/Buzzer";
const char topic_7[] = MQTT_TOPIC_PREFIX "/RX/Led";
const char topic_8[] = MQTT_TOPIC_PREFIX "/Chuva";
const char topic_9[] = MQTT_TOPIC_PREFIX "/Ar";
const char topic_10[] = MQTT_TOPIC_PREFIX "/Velocidade";
const char topic_11[] = MQTT_TOPIC_PREFIX "/Inclinacao";
const char topic_12[] = MQTT_TOPIC_PREFIX "/Gas";

const long interval = 1000;
unsigned long previousMillis = 0;

// Distance Sensor Variables
float duration_T, distance_T;
const int trigPin_T = 38;
const int echoPin_T = 36;
float duration_F, distance_F;
const int trigPin_F = 39;
const int echoPin_F = 37;

// Buzzer Status
int buzzerON = 0;

// Car Movement
int MoveForward = 0;
int MoveBackwards = 0;
int TurnRight = 0;
int TurnLeft = 0;
int currentMotorVelociry = 200;
int MovementMSG = 0;
String movMSG;
String currentMovMSG;
int movMSGArrayPos = 0;
int Movement1 = 0;
String mov1 = "WDWDWDWD";
String currentMov1;
int mov1ArrayPos = 0;
int Movement2 = 0;
String mov2 = "WSSWAWASDSDDWDWDWD";
String currentMov2;
int mov2ArrayPos = 0;

// Compass Variables
float xLastValue;
float yLastValue;
float zLastValue;
float headingDegrees;
float xyHeadingDegrees;
float zxHeadingDegrees;
float lastPosVelocity;
float tempoInicial;
float acceleration;

//
int gValue;

WiFiClient wifiClient;
MqttClient mqttClient(wifiClient);

void onMessageReceived(int messageSize) {
  Serial.println("Received a message!");

  // Print the topic
  String topic = mqttClient.messageTopic();
  Serial.print("Topic: ");
  Serial.println(topic);
  String msg1 = "";
  // Read and print the payload
  Serial.print("Message: ");
  while (mqttClient.available()) {
    char msg = (char)mqttClient.read();

    //Serial.print((char)mqttClient.read());
    msg1 = msg1 + (String)msg;
  }
  Serial.println(msg1);
  if (msg1.equals("buzzer_node")) {
    digitalWrite(buzzerPin, HIGH);
    delay(1000);
    digitalWrite(buzzerPin, LOW);
  }
  Serial.print(" true: ");
  Serial.println(msg1.equals("true"));
  Serial.print(" false: ");
  Serial.println(msg1.equals("false"));
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Led")) {
    if (msg1.equals("true")) digitalWrite(ledPin, HIGH);
    if (msg1.equals("false")) digitalWrite(ledPin, LOW);
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Motor")) {
    currentMotorVelociry = msg1.toInt();
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/MOV_MSG")) {
    if (msg1.startsWith("Mov_")) {
      carMovMSG(msg1);
      MovementMSG = 1;
      currentMovMSG = movMSG;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/MOV1")) {
    if (msg1.equals("MOV1")) {
      Movement1 = 1;
      currentMov1 = mov1;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/MOV2")) {
    if (msg1.equals("MOV2")) {
      Movement2 = 1;
      currentMov2 = mov2;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Forward")) {
    if (msg1.equals("UP")) {
      MoveForward = 1;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Backwards")) {
    if (msg1.equals("DOWN")) {
      MoveBackwards = 1;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Left")) {
    if (msg1.equals("LEFT")) {
      TurnLeft = 1;
    }
  }
  if (topic.equals(MQTT_TOPIC_PREFIX "/RX/Right")) {
    if (msg1.equals("RIGHT")) {
      TurnRight = 1;
    }
  }
  Serial.println();
}

void setup() {
  // Initialize Back Distance Sensor
  pinMode(trigPin_T, OUTPUT);
  pinMode(echoPin_T, INPUT);
  // Initialize Front Distance Sensor
  pinMode(trigPin_F, OUTPUT);
  pinMode(echoPin_F, INPUT);
  // Initialize Wire
  Wire.begin();
  Wire1.begin();
  // Initialize Light Sensor
  TSL2561.init();
  // Initialize Buzzer
  pinMode(buzzerPin, OUTPUT);
  // Initialize Front LEDs
  pinMode(ledPin, OUTPUT);
  // Initialize Rain Sensor
  pinMode(WATER_SENSOR, INPUT);
  // Initialize Air Quality Sensor
  pinMode(AIR_SENSOR, INPUT);
  Serial.begin(9600);

  // Attempt to connect to WiFi network:
  Serial.print("Attempting to connect to WPA SSID: ");
  Serial.println(ssid);
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    // failed, retry
    Serial.print(".");
    delay(5000);
  }
  Serial.println("You're connected to the network");
  Serial.println();
  // You can provide a username and password for authentication
  mqttClient.setUsernamePassword(mqtt_user, mqtt_password);
  // Attempt to connect to MQTT Broker:
  Serial.print("Attempting to connect to the MQTT broker: ");
  Serial.println(mqtt_broker);

  if (!mqttClient.connect(mqtt_broker, port)) {
    Serial.print("MQTT connection failed! Error code = ");
    Serial.println(mqttClient.connectError());
    while (1)
      ;
  }

  Serial.println("You're connected to the MQTT broker!");
  Serial.println();
  // Subscrite to Topics
  subscribeTopics();
  // On Reciving Message on Subscribed Topics
  mqttClient.onMessage(onMessageReceived);
  // Setup Buzzer and LEDs
  runSetup();
}

void loop() {
  mqttClient.poll();
  // Publish a message every 10 seconds
  static unsigned long lastMsg = 0;
  static unsigned long lastTurn = 0;
  static unsigned long lastMove = 0;
  static unsigned long lastAutoMove = 0;
  unsigned long now = millis();
  bmm150_mag_data value;
  compass(value);
  // Get Front and Back Distance Values
  distance();
  // Verifies if distance is closer than X Value
  isDistanceClose(20);
  isThereGas(gValue);
  gValue = readSensor();
  if (now - lastTurn > 687) {
    lastTurn = now;
    if (TurnLeft == 2) {
      stopMovement();
      TurnLeft = 0;
    }
    if (TurnLeft == 1) {
      directionLeft();
      TurnLeft = 2;
    }

    if (TurnRight == 2) {
      stopMovement();
      TurnRight = 0;
    }
    if (TurnRight == 1) {
      directionRight();
      TurnRight = 2;
    }
  }

  if (now - lastMove > 2000) {
    lastMove = now;
    changeBuzzer("OFF");
    if (MoveForward == 2) {
      stopMovement();
      MoveForward = 0;
    }
    if (MoveForward == 1) {
      directionFront();
      MoveForward = 2;
    }
    if (MoveBackwards == 2) {
      stopMovement();
      MoveBackwards = 0;
    }
    if (MoveBackwards == 1) {
      directionBack();
      MoveBackwards = 2;
    }
  }

  if (now - lastAutoMove > 2500) {
    lastAutoMove = now;
    if (MovementMSG == 1) {
      if ((movMSGArrayPos + 1) > currentMovMSG.length()) {
        MovementMSG = 0;
        movMSGArrayPos = 0;
        currentMovMSG = "";
        movMSG = "";
      } else {
        Serial.println("MSGMOV: " + currentMovMSG);
        convertChar2Mov(currentMovMSG.substring(movMSGArrayPos, (movMSGArrayPos + 1)));
        movMSGArrayPos++;
      }
    }
    if (Movement1 == 1) {
      if ((mov1ArrayPos + 1) > currentMov1.length()) {
        Movement1 = 0;
        mov1ArrayPos = 0;
        Serial.println("Mov1 : " + currentMov1);
        Serial.println("Mov1 tamanho : " + String(currentMov1.length()));
      } else {
        Serial.println(String(currentMov1.substring(mov1ArrayPos, (mov1ArrayPos + 1))));
        convertChar2Mov(currentMov1.substring(mov1ArrayPos, (mov1ArrayPos + 1)));
        mov1ArrayPos++;
      }
    }
    if (Movement2 == 1) {
      if ((mov2ArrayPos + 1) > currentMov2.length()) {
        Movement2 = 0;
        mov2ArrayPos = 0;
      } else {
        convertChar2Mov(currentMov2.substring(mov2ArrayPos, (mov2ArrayPos + 1)));
        mov2ArrayPos++;
      }
    }
  }

  if (now - lastMsg > 10000) {
    lastMsg = now;
    float t = dht22.getTemperature();
    float h = dht22.getHumidity();
    luxLight(TSL2561.readVisibleLux());
    // Print Sended Message
    printSendedMessage(topic_1, String(t));
    printSendedMessage(topic_2, String(h));
    printSendedMessage(topic_4, String(distance_F));
    printSendedMessage(topic_5, String(distance_T));

    Serial.print("Sending message to topic - ");
    Serial.print(MQTT_TOPIC_PREFIX "/Luz/Ambiente");
    Serial.print(" : ");
    Serial.println(TSL2561.readVisibleLux());

    Serial.print("Sending message to topic - ");
    Serial.print(MQTT_TOPIC_PREFIX "/Luz/IR");
    Serial.print(" : ");
    Serial.println(TSL2561.readIRLuminosity());

    Serial.print("Sending message to topic - ");
    Serial.print(MQTT_TOPIC_PREFIX "/Luz/Exposuicao");
    Serial.print(" : ");
    Serial.println(TSL2561.readFSpecLuminosity());

    printSendedMessage(topic_8, String(digitalRead(WATER_SENSOR)));
    printSendedMessage(topic_9, String(analogRead(AIR_SENSOR)));
    printSendedMessage(topic_10, String(xyHeadingDegrees));
    printSendedMessage(topic_11, String((zxHeadingDegrees + 90.38)));
    printSendedMessage(topic_12, String(gValue));

    Serial.println("X :" + String(xLastValue));
    Serial.println("Y :" + String(yLastValue));

    // send message, the Print interface can be used to set the message contents
    sendMessage(topic_1, String(t));
    sendMessage(topic_2, String(h));
    sendMessage(topic_4, String(distance_F));
    sendMessage(topic_5, String(distance_T));

    mqttClient.beginMessage(MQTT_TOPIC_PREFIX "/Luz/Ambiente");
    mqttClient.print(TSL2561.readVisibleLux());
    mqttClient.endMessage();

    mqttClient.beginMessage(MQTT_TOPIC_PREFIX "/Luz/IR");
    mqttClient.print(TSL2561.readIRLuminosity());
    mqttClient.endMessage();

    mqttClient.beginMessage(MQTT_TOPIC_PREFIX "/Luz/Exposicao");
    mqttClient.print(TSL2561.readFSpecLuminosity());
    mqttClient.endMessage();

    sendMessage(topic_8, String(digitalRead(WATER_SENSOR)));
    sendMessage(topic_9, String(analogRead(AIR_SENSOR)));
    sendMessage(topic_10, String(xyHeadingDegrees));
    sendMessage(topic_11, String((zxHeadingDegrees + 90.38)));
    sendMessage(topic_12, String(gValue));
  }
}

void printSendedMessage(String topic, String data) {
  Serial.print("Sending message to topic - ");
  Serial.print(topic + " : ");
  Serial.println(data);
}

void sendMessage(String topic, String data) {
  mqttClient.beginMessage(topic);
  mqttClient.print(data);
  mqttClient.endMessage();
}

void luxLight(long lux) {
  if (lux <= 70)
    digitalWrite(ledPin, HIGH);
  else digitalWrite(ledPin, LOW);
}

void compass(bmm150_mag_data value) {
  bmm.read_mag_data();

  value.x = bmm.raw_mag_data.raw_datax;
  value.y = bmm.raw_mag_data.raw_datay;
  value.z = bmm.raw_mag_data.raw_dataz;

  float xyHeading = atan2(value.x, value.y);
  float zxHeading = atan2(value.z, value.x);
  float heading = xyHeading;

  if (heading < 0) {
    heading += 2 * PI;
  }
  if (heading > 2 * PI) {
    heading -= 2 * PI;
  }
  headingDegrees = heading * 180 / M_PI;
  xyHeadingDegrees = xyHeading * 180 / M_PI;
  zxHeadingDegrees = zxHeading * 180 / M_PI;
}

void distance() {
  //Traseira
  digitalWrite(trigPin_T, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin_T, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin_T, LOW);

  duration_T = pulseIn(echoPin_T, HIGH);

  distance_T = (duration_T * 0.0343) / 2;

  //Frontal
  digitalWrite(trigPin_F, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin_F, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin_F, LOW);

  duration_F = pulseIn(echoPin_F, HIGH);

  distance_F = (duration_F * 0.0343) / 2;
}

void isDistanceClose(int dist) {
  if ((distance_F < dist && distance_F > 0)) {
    changeBuzzer("");
    stopMovement();
    MoveForward = 0;
    TurnRight = 0;
    TurnLeft = 0;
    MovementMSG = 0;
    Movement1 = 0;
    Movement2 = 0;
    MoveBackwards = 0;
  }
  if ((distance_T < dist && distance_T > 0)) {
    changeBuzzer("");
    stopMovement();
    MoveForward = 0;
    TurnRight = 0;
    TurnLeft = 0;
    MovementMSG = 0;
    Movement1 = 0;
    Movement2 = 0;
    MoveBackwards = 0;
  }
}

void isThereGas(int value) {
  if (value > 140) {
    changeBuzzer("");
  } else {
    changeBuzzer("OFF");
  }
}

void changeBuzzer(String status) {
  if (buzzerON == 0 && status.equals("")) {
    digitalWrite(buzzerPin, HIGH);
    buzzerON = 1;
  }
  if (buzzerON == 1 && status.equals("OFF")) {
    digitalWrite(buzzerPin, LOW);
    buzzerON = 0;
  }
}

void directionFront() {
  //direction (no motor start without this)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0xaa);              // Direction control header
  Wire.write(0x06);              // send direction control information BothClockWise=0x0a, BothAntiClockWise=0x05, M1CWM2ACW=0x06, M1ACWM2CW=0x09
  Wire.write(0x01);              // need to send this byte as the third byte(no meaning)
  Wire.endTransmission();

  //motor PWM frequence (1-65535)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x84);              // set pwm frequence header
  Wire.write(0x4F);              // pwm frequence LSB
  Wire.write(0x4F);              // pwm frequence MSB
  Wire.endTransmission();        //frequence=20224 Hz

  //motor speed (0-255)
  Wire.beginTransmission(0x0f);      // begin transmission
  Wire.write(0x82);                  // set pwm header
  Wire.write(currentMotorVelociry);  // send speed of motor1
  Wire.write(currentMotorVelociry);  // send speed of motor2
  Wire.endTransmission();
}

void directionBack() {
  //direction (no motor start without this)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0xaa);              // Direction control header
  Wire.write(0x09);              // send direction control information BothClockWise=0x0a, BothAntiClockWise=0x05, M1CWM2ACW=0x06, M1ACWM2CW=0x09
  Wire.write(0x01);              // need to send this byte as the third byte(no meaning)
  Wire.endTransmission();

  //motor PWM frequence (1-65535)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x84);              // set pwm frequence header
  Wire.write(0x4F);              // pwm frequence LSB
  Wire.write(0x4F);              // pwm frequence MSB
  Wire.endTransmission();        //frequence=20224 Hz

  //motor speed (0-255)
  Wire.beginTransmission(0x0f);      // begin transmission
  Wire.write(0x82);                  // set pwm header
  Wire.write(currentMotorVelociry);  // send speed of motor1
  Wire.write(currentMotorVelociry);  // send speed of motor2
  Wire.endTransmission();
}

void directionLeft() {
  //direction (no motor start without this)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0xaa);              // Direction control header
  Wire.write(0x05);              // send direction control information BothClockWise=0x0a, BothAntiClockWise=0x05, M1CWM2ACW=0x06, M1ACWM2CW=0x09
  Wire.write(0x01);              // need to send this byte as the third byte(no meaning)
  Wire.endTransmission();

  //motor PWM frequence (1-65535)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x84);              // set pwm frequence header
  Wire.write(0x4F);              // pwm frequence LSB
  Wire.write(0x4F);              // pwm frequence MSB
  Wire.endTransmission();        //frequence=20224 Hz

  //motor speed (0-255)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x82);              // set pwm header
  Wire.write(200);               // send speed of motor1
  Wire.write(200);               // send speed of motor2
  Wire.endTransmission();
}

void directionRight() {
  //direction (no motor start without this)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0xaa);              // Direction control header
  Wire.write(0x0a);              // send direction control information BothClockWise=0x0a, BothAntiClockWise=0x05, M1CWM2ACW=0x06, M1ACWM2CW=0x09
  Wire.write(0x01);              // need to send this byte as the third byte(no meaning)
  Wire.endTransmission();

  //motor PWM frequence (1-65535)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x84);              // set pwm frequence header
  Wire.write(0x4F);              // pwm frequence LSB
  Wire.write(0x4F);              // pwm frequence MSB
  Wire.endTransmission();        //frequence=20224 Hz

  //motor speed (0-255)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x82);              // set pwm header
  Wire.write(200);               // send speed of motor1
  Wire.write(200);               // send speed of motor2
  Wire.endTransmission();
}

void stopMovement() {
  //direction (no motor start without this)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0xaa);              // Direction control header
  Wire.write(0x0a);              // send direction control information BothClockWise=0x0a, BothAntiClockWise=0x05, M1CWM2ACW=0x06, M1ACWM2CW=0x09
  Wire.write(0x01);              // need to send this byte as the third byte(no meaning)
  Wire.endTransmission();

  //motor PWM frequence (1-65535)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x84);              // set pwm frequence header
  Wire.write(0x4F);              // pwm frequence LSB
  Wire.write(0x4F);              // pwm frequence MSB
  Wire.endTransmission();        //frequence=20224 Hz

  //motor speed (0-255)
  Wire.beginTransmission(0x0f);  // begin transmission
  Wire.write(0x82);              // set pwm header
  Wire.write(0);                 // send speed of motor1
  Wire.write(0);                 // send speed of motor2
  Wire.endTransmission();
}

void carMovMSG(String msg) {
  msg = msg.substring(4);
  msg = msg.substring(0, (msg.length() - 4));
  movMSG = msg;
}

void convertChar2Mov(String msgChar) {
  if (msgChar.equals("W") || msgChar.equals("w")) MoveForward = 1;
  if (msgChar.equals("A") || msgChar.equals("a")) TurnLeft = 1;
  if (msgChar.equals("S") || msgChar.equals("s")) MoveBackwards = 1;
  if (msgChar.equals("D") || msgChar.equals("d")) TurnRight = 1;
}

void runSetup() {
  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
  delay(100);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);
  delay(100);
  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
  delay(100);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);
}

int readSensor() {
  unsigned int sensorValue = analogRead(Gas_Sensor);             // Read the analog value from sensor
  unsigned int outputValue = map(sensorValue, 0, 1023, 0, 255);  // map the 10-bit data to 8-bit data
  return outputValue;                                            // Return analog moisture value
  // 150 valor base para ser bom valor
}

void subscribeTopics() {
  // Subscribe to the topic to receive messages
  String full_topic_1_read = MQTT_TOPIC_PREFIX "/RX/Buzzer";
  mqttClient.subscribe(full_topic_1_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_1_read);
  // Subscribe to the topic to receive messages
  String full_topic_2_read = MQTT_TOPIC_PREFIX "/RX/Led";
  mqttClient.subscribe(full_topic_2_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_2_read);
  // Subscribe to the topic to receive messages
  String full_topic_3_read = MQTT_TOPIC_PREFIX "/RX/MOV_MSG";
  mqttClient.subscribe(full_topic_3_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_3_read);
  // Subscribe to the topic to receive messages
  String full_topic_4_read = MQTT_TOPIC_PREFIX "/RX/MOV1";
  mqttClient.subscribe(full_topic_4_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_4_read);
  // Subscribe to the topic to receive messages
  String full_topic_5_read = MQTT_TOPIC_PREFIX "/RX/MOV2";
  mqttClient.subscribe(full_topic_5_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_5_read);
  // Subscribe to the topic to receive messages
  String full_topic_6_read = MQTT_TOPIC_PREFIX "/RX/Motor";
  mqttClient.subscribe(full_topic_6_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_6_read);
  // Subscribe to the topic to receive messages
  String full_topic_7_read = MQTT_TOPIC_PREFIX "/RX/Forward";
  mqttClient.subscribe(full_topic_7_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_7_read);
  // Subscribe to the topic to receive messages
  String full_topic_8_read = MQTT_TOPIC_PREFIX "/RX/Backwards";
  mqttClient.subscribe(full_topic_8_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_8_read);
  // Subscribe to the topic to receive messages
  String full_topic_9_read = MQTT_TOPIC_PREFIX "/RX/Left";
  mqttClient.subscribe(full_topic_9_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_9_read);
  // Subscribe to the topic to receive messages
  String full_topic_10_read = MQTT_TOPIC_PREFIX "/RX/Right";
  mqttClient.subscribe(full_topic_10_read.c_str());
  Serial.print("Subscribed to topic: ");
  Serial.println(full_topic_10_read);
}