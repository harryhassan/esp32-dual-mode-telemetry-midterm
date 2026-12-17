#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.emqx.io";
const char* topic = "cse/lab/group1/temperature";

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

int mode = 2;
unsigned long lastMsg = 0;
int seq_no = 0;
float T_reference = 0.0;
bool isFirst = true;
int event_counter = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(100);

  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    String id = "ESP32_T3_" + String(random(0xffff), HEX);
    client.connect(id.c_str());
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 2000) {
    lastMsg = now;

    float t = dht.readTemperature();
    if (isnan(t)) return;

    seq_no++;
    String tempStr = String(t, 1);
    String payload = "{\"device_id\":\"123\",\"temp\":" + tempStr + ",\"seq_no\":" + String(seq_no) + ",\"com_mode\":" + String(mode) + "}";

    if (mode == 1) {
      client.publish(topic, payload.c_str());
      Serial.println("Periodic: " + payload);
    } else {
      if (isFirst) {
        if (client.publish(topic, payload.c_str())) {
          T_reference = t;
          isFirst = false;
          Serial.println("Initial Ref: " + payload);
        }
      } else {
        if (abs(t - T_reference) >= 2.0) {
          event_counter++;
          if (event_counter >= 2) {
            if (client.publish(topic, payload.c_str())) {
              T_reference = t;
              event_counter = 0;
              Serial.println("Event Sent: " + payload);
            }
          }
        } else {
          event_counter = 0;
        }
      }
    }
    Serial.print("MQTT State: ");
    Serial.println(client.state());
  }
}