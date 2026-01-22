#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

const char* WIFI_SSID = "Redmi Note";
const char* WIFI_PASS = "Password";

const char* MQTT_HOST = "xxx.xxx.xxx.xxx";   
const int   MQTT_PORT = 1883;

const char* TOPIC_IMU = "imu/mpu6050";

WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long lastSend = 0;

void connectWiFi() {
  Serial.print("Connecting WiFi: "); Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
    if (millis() - t0 > 15000) {  
      Serial.println("\nWiFi connect timeout. Restarting...");
      ESP.restart();
    }
  }
  Serial.println("\nWiFi Connected ✅");
  Serial.print("ESP32 IP: "); Serial.println(WiFi.localIP());
}

void mqttDebugState(int st){
  Serial.print("MQTT state = "); Serial.println(st);
}

void connectMQTT() {
  mqtt.setServer(MQTT_HOST, MQTT_PORT);

  while (!mqtt.connected()) {
    Serial.print("Connecting MQTT to ");
    Serial.print(MQTT_HOST); Serial.print(":"); Serial.println(MQTT_PORT);

    String cid = "esp32-imu-" + String((uint32_t)ESP.getEfuseMac(), HEX);

    bool ok = mqtt.connect(cid.c_str());
    if (ok) {
      Serial.println("MQTT Connected ");
    } else {
      Serial.println("MQTT Connect Failed ");
      mqttDebugState(mqtt.state());
      delay(1500);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(); 

  connectWiFi();
  connectMQTT();

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found ");
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("ESP32 + MPU6050 Ready ");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  if (millis() - lastSend < 50) return;
  lastSend = millis();

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float ax = a.acceleration.x / 9.80665;
  float ay = a.acceleration.y / 9.80665;
  float az = a.acceleration.z / 9.80665;

  float gx = g.gyro.x * 57.2958;
  float gy = g.gyro.y * 57.2958;
  float gz = g.gyro.z * 57.2958;

  float roll  = atan2(ay, az) * 57.2958;
  float pitch = atan2(-ax, sqrt(ay*ay + az*az)) * 57.2958;

  char payload[256];
  snprintf(payload, sizeof(payload),
    "{\"ax\":%.3f,\"ay\":%.3f,\"az\":%.3f,\"gx\":%.2f,\"gy\":%.2f,\"gz\":%.2f,\"roll\":%.2f,\"pitch\":%.2f}",
    ax, ay, az, gx, gy, gz, roll, pitch
  );

  bool sent = mqtt.publish(TOPIC_IMU, payload);

  Serial.print("PUB -> "); Serial.print(TOPIC_IMU);
  Serial.print(" | "); Serial.print(sent ? "OK" : "FAIL");
  Serial.print(" | "); Serial.println(payload);

  if (!sent) {
    mqttDebugState(mqtt.state());
  }
}
