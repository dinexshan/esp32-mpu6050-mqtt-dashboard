# ESP32 MPU6050 MQTT Web Dashboard 🚀

A real-time IoT project that reads motion data from the **MPU6050 (IMU sensor)** using **ESP32**, publishes the values via **MQTT**, and displays them live on a **web frontend dashboard**.

## 🔥 Features
- Reads **Accelerometer + Gyroscope** data from MPU6050
- Calculates **Roll & Pitch**
- Publishes sensor data as **JSON** using MQTT
- Laptop acts as a **Mosquitto MQTT Broker**
- Web dashboard subscribes via **MQTT WebSocket** and shows live values

## 🛠 Tech Stack
- **ESP32 (Arduino IDE)**
- **MPU6050 Sensor**
- **MQTT Protocol**
- **Mosquitto Broker (Laptop)**
- **HTML + JavaScript (mqtt.js)** for frontend

## 📡 MQTT Topics
| Topic | Type | Description |
|------|------|-------------|
| `imu/mpu6050` | Publish | MPU6050 sensor data (JSON) |

Example payload:
```json
{
  "ax": 0.012,
  "ay": -0.034,
  "az": 0.984,
  "gx": 1.20,
  "gy": -0.40,
  "gz": 0.05,
  "roll": 2.15,
  "pitch": -1.60
}
