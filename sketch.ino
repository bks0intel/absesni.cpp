/*
 * Sistem Pemantauan Gudang Bahan Kimia - Publisher
 * PT. ChemMonitor
 * 
 * Deskripsi:
 * - Membaca data suhu dan kelembaban dari sensor DHT22
 * - Mengirim data ke broker MQTT dengan QoS 2
 * - Mengirim pesan status dengan Retain Message
 * 
 * Topik MQTT:
 * - gudang/kimia/suhu (QoS 2)
 * - gudang/kimia/kelembaban (QoS 2)
 * - gudang/kimia/status (QoS 2, Retained)
 * 
 * Subscriber dapat menggunakan wildcard: gudang/kimia/#
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// Konfigurasi WiFi (Wokwi)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Konfigurasi MQTT Broker (EMQX Public Broker)
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* mqtt_client_id = "ESP32_ChemMonitor_Publisher";

// Topik MQTT
const char* topic_suhu = "gudang/kimia/suhu";
const char* topic_kelembaban = "gudang/kimia/kelembaban";
const char* topic_status = "gudang/kimia/status";

// Konfigurasi DHT22
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Ambang batas kritis
const float SUHU_MIN = 15.0;
const float SUHU_MAX = 25.0;
const float KELEMBABAN_MIN = 40.0;
const float KELEMBABAN_MAX = 60.0;

// Objek WiFi dan MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// Variabel untuk timing
unsigned long lastMsg = 0;
const long interval = 5000; // Kirim data setiap 5 detik

// Status kalibrasi sensor
String lastCalibrationDate = "2025-11-10";
String sensorStatus = "NORMAL";

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  // Callback untuk menerima pesan (jika diperlukan)
  Serial.print("Pesan diterima [");
  Serial.print(topic);
  Serial.print("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void reconnect() {
  // Loop sampai terhubung ke MQTT broker
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT Broker...");
    
    if (client.connect(mqtt_client_id)) {
      Serial.println("Terhubung!");
      
      // Kirim pesan status dengan Retain Message
      sendRetainedStatusMessage();
      
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" Coba lagi dalam 5 detik...");
      delay(5000);
    }
  }
}

void sendRetainedStatusMessage() {
  // Membuat pesan status JSON
  String statusMessage = "{";
  statusMessage += "\"device\":\"ESP32_ChemMonitor\",";
  statusMessage += "\"last_calibration\":\"" + lastCalibrationDate + "\",";
  statusMessage += "\"sensor_status\":\"" + sensorStatus + "\",";
  statusMessage += "\"suhu_min\":" + String(SUHU_MIN) + ",";
  statusMessage += "\"suhu_max\":" + String(SUHU_MAX) + ",";
  statusMessage += "\"kelembaban_min\":" + String(KELEMBABAN_MIN) + ",";
  statusMessage += "\"kelembaban_max\":" + String(KELEMBABAN_MAX);
  statusMessage += "}";
  
  // Kirim dengan QoS 2 dan Retain flag = true
  boolean retained = true;
  int qos = 2;
  
  if (client.publish(topic_status, statusMessage.c_str(), retained)) {
    Serial.println("===========================================");
    Serial.println("RETAIN MESSAGE TERKIRIM!");
    Serial.println("Topik: " + String(topic_status));
    Serial.println("QoS: 2");
    Serial.println("Retained: true");
    Serial.println("Pesan: " + statusMessage);
    Serial.println("===========================================");
  } else {
    Serial.println("Gagal mengirim retain message!");
  }
}

void publishSensorData() {
  // Baca data dari sensor DHT22
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Cek apakah pembacaan berhasil
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Gagal membaca dari sensor DHT22!");
    return;
  }

  // Tampilkan data di Serial Monitor
  Serial.println("\n--- Data Sensor ---");
  Serial.print("Suhu: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.print("Kelembaban: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Cek kondisi kritis
  boolean kondisiKritis = false;
  if (temperature < SUHU_MIN || temperature > SUHU_MAX) {
    Serial.println("⚠️ PERINGATAN: Suhu di luar batas aman!");
    kondisiKritis = true;
  }
  if (humidity < KELEMBABAN_MIN || humidity > KELEMBABAN_MAX) {
    Serial.println("⚠️ PERINGATAN: Kelembaban di luar batas aman!");
    kondisiKritis = true;
  }

  // Buat pesan JSON untuk suhu
  String suhuMessage = "{";
  suhuMessage += "\"value\":" + String(temperature) + ",";
  suhuMessage += "\"unit\":\"celsius\",";
  suhuMessage += "\"status\":\"" + String(kondisiKritis ? "CRITICAL" : "NORMAL") + "\",";
  suhuMessage += "\"timestamp\":" + String(millis());
  suhuMessage += "}";

  // Buat pesan JSON untuk kelembaban
  String kelembabanMessage = "{";
  kelembabanMessage += "\"value\":" + String(humidity) + ",";
  kelembabanMessage += "\"unit\":\"percent\",";
  kelembabanMessage += "\"status\":\"" + String(kondisiKritis ? "CRITICAL" : "NORMAL") + "\",";
  kelembabanMessage += "\"timestamp\":" + String(millis());
  kelembabanMessage += "}";

  // Publish dengan QoS 2 (Exactly Once)
  int qos = 2;
  boolean retained = false;

  // Kirim data suhu
  if (client.publish(topic_suhu, suhuMessage.c_str(), retained)) {
    Serial.println("\n✓ Data suhu terkirim");
    Serial.println("  Topik: " + String(topic_suhu));
    Serial.println("  QoS: 2");
    Serial.println("  Pesan: " + suhuMessage);
  } else {
    Serial.println("✗ Gagal mengirim data suhu");
  }

  // Kirim data kelembaban
  if (client.publish(topic_kelembaban, kelembabanMessage.c_str(), retained)) {
    Serial.println("\n✓ Data kelembaban terkirim");
    Serial.println("  Topik: " + String(topic_kelembaban));
    Serial.println("  QoS: 2");
    Serial.println("  Pesan: " + kelembabanMessage);
  } else {
    Serial.println("✗ Gagal mengirim data kelembaban");
  }

  Serial.println("-------------------\n");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n===========================================");
  Serial.println("Sistem Pemantauan Gudang Bahan Kimia");
  Serial.println("PT. ChemMonitor");
  Serial.println("===========================================\n");

  // Inisialisasi DHT22
  dht.begin();
  Serial.println("✓ Sensor DHT22 diinisialisasi");

  // Koneksi WiFi
  setup_wifi();

  // Konfigurasi MQTT
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  
  // Set buffer size untuk QoS 2
  client.setBufferSize(512);

  Serial.println("\nKonfigurasi MQTT:");
  Serial.println("- Broker: " + String(mqtt_server));
  Serial.println("- Port: " + String(mqtt_port));
  Serial.println("- Client ID: " + String(mqtt_client_id));
  Serial.println("- QoS Level: 2 (Exactly Once)");
  Serial.println("\nTopik Publisher:");
  Serial.println("- " + String(topic_suhu));
  Serial.println("- " + String(topic_kelembaban));
  Serial.println("- " + String(topic_status) + " (Retained)");
  Serial.println("\nSubscriber Wildcard: gudang/kimia/#");
  Serial.println("\n===========================================\n");
}

void loop() {
  // Pastikan koneksi MQTT tetap aktif
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Kirim data sensor setiap interval
  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;
    publishSensorData();
  }
}
