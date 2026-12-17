#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define DATA_PIN  26
#define CLOCK_PIN 27
#define LATCH_PIN 14

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.emqx.io";
const char* topic = "wokwi/led_display/cmd";

WiFiClient espClient;
PubSubClient client(espClient);

const uint32_t P_ON   = 0x3FFFFFFF;
const uint32_t P_OFF  = 0x00000000;
const uint32_t P_ZERO = 0x0E38E38E;
const uint32_t P_H    = 0x1139F391;

void sendData(uint32_t data) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, (data >> 24) & 0xFF);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, (data >> 16) & 0xFF);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, (data >> 8) & 0xFF);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, data & 0xFF);
  digitalWrite(LATCH_PIN, HIGH);
}

void blinkThree(uint32_t data) {
  for (int i = 0; i < 3; i++) {
    sendData(data);
    delay(500);
    sendData(P_OFF);
    delay(300);
  }
  sendData(data);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();

  if (msg.equalsIgnoreCase("ON")) {
    sendData(P_ON);
  } else if (msg.equalsIgnoreCase("OFF")) {
    sendData(P_OFF);
  } else if (msg.equalsIgnoreCase("0")) {
    blinkThree(P_ZERO);
  } else if (msg.equalsIgnoreCase("H")) {
    blinkThree(P_H);
  }
}

void reconnect() {
  while (!client.connected()) {
    String id = "ESP32_T2_" + String(random(0xffff), HEX);
    if (client.connect(id.c_str())) {
      client.subscribe(topic);
    } else {
      delay(500);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  sendData(P_OFF);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(100);

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}