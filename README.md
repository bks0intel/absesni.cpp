# 🏭 Sistem Pemantauan Gudang Bahan Kimia - Publisher

## PT. ChemMonitor

Sistem IoT untuk pemantauan suhu dan kelembaban gudang bahan kimia menggunakan ESP32, sensor DHT22, dan protokol MQTT dengan QoS 2.

---

## 📋 Deskripsi Proyek

Sistem ini dirancang untuk memantau kondisi lingkungan gudang penyimpanan bahan kimia sensitif. Setiap penyimpangan dari kondisi optimal akan dicatat dan dikirimkan secara real-time ke sistem notifikasi menggunakan protokol MQTT.

### Fitur Utama:
- ✅ Pembacaan suhu dan kelembaban real-time dari sensor DHT22
- ✅ Pengiriman data dengan QoS 2 (Exactly Once) untuk keandalan maksimal
- ✅ Retain Message untuk status kalibrasi sensor
- ✅ Deteksi kondisi kritis otomatis
- ✅ Wildcard subscription untuk kemudahan monitoring
- ✅ Format data JSON terstruktur

---

## 🛠️ Komponen Hardware

| Komponen | Spesifikasi | Fungsi |
|----------|-------------|--------|
| ESP32 DevKit V1 | WiFi + Bluetooth | Mikrokontroler utama |
| DHT22 | Sensor suhu & kelembaban | Pembacaan data lingkungan |
| Kabel Jumper | - | Koneksi sensor |

### Koneksi Pin:
```
DHT22          ESP32
-----          -----
VCC    ----    3V3
GND    ----    GND
DATA   ----    GPIO 15
```

---

## 📦 Library yang Digunakan

```cpp
#include <WiFi.h>           // Koneksi WiFi ESP32
#include <PubSubClient.h>   // MQTT Client
#include <DHT.h>            // Sensor DHT22
```

### Instalasi Library (Arduino IDE):
1. Buka **Tools** → **Manage Libraries**
2. Install library berikut:
   - `PubSubClient` by Nick O'Leary
   - `DHT sensor library` by Adafruit
   - `Adafruit Unified Sensor` (dependency)

---

## 🚀 Cara Menggunakan di Wokwi

### Langkah 1: Buat Proyek Baru
1. Buka [Wokwi.com](https://wokwi.com)
2. Klik **New Project** → **ESP32**

### Langkah 2: Upload File
1. Copy isi file `sketch.ino` ke editor Wokwi
2. Copy isi file `diagram.json` ke tab **diagram.json**

### Langkah 3: Konfigurasi (Opsional)
Edit parameter di `sketch.ino` jika diperlukan:

```cpp
// Konfigurasi MQTT Broker
const char* mqtt_server = "broker.emqx.io";  // Ganti jika perlu
const int mqtt_port = 1883;

// Ambang batas kritis
const float SUHU_MIN = 15.0;        // °C
const float SUHU_MAX = 25.0;        // °C
const float KELEMBABAN_MIN = 40.0;  // %
const float KELEMBABAN_MAX = 60.0;  // %

// Interval pengiriman data
const long interval = 5000;  // 5 detik (dalam milidetik)
```

### Langkah 4: Jalankan Simulasi
1. Klik tombol **Start Simulation** (▶️)
2. Buka **Serial Monitor** untuk melihat log
3. Tunggu hingga ESP32 terhubung ke WiFi dan MQTT broker

### Langkah 5: Ubah Nilai Sensor (Testing)
1. Klik pada sensor **DHT22** di diagram
2. Ubah nilai **Temperature** dan **Humidity**
3. Amati perubahan di Serial Monitor dan pesan MQTT

---

## 📡 Topik MQTT

### Publisher Topics:

| Topik | QoS | Retained | Interval | Deskripsi |
|-------|-----|----------|----------|-----------|
| `gudang/kimia/suhu` | 2 | ❌ | 5 detik | Data suhu dalam °C |
| `gudang/kimia/kelembaban` | 2 | ❌ | 5 detik | Data kelembaban dalam % |
| `gudang/kimia/status` | 2 | ✅ | Saat koneksi | Status kalibrasi & ambang batas |

### Subscriber Wildcard:
```
gudang/kimia/#
```
Topik ini akan menerima **semua** pesan dari `gudang/kimia/suhu`, `gudang/kimia/kelembaban`, dan `gudang/kimia/status`.

---

## 📊 Format Data

### Data Suhu
```json
{
  "value": 22.5,
  "unit": "celsius",
  "status": "NORMAL",
  "timestamp": 12345678
}
```

### Data Kelembaban
```json
{
  "value": 55.0,
  "unit": "percent",
  "status": "NORMAL",
  "timestamp": 12345678
}
```

### Status Sistem (Retained)
```json
{
  "device": "ESP32_ChemMonitor",
  "last_calibration": "2025-11-10",
  "sensor_status": "NORMAL",
  "suhu_min": 15.0,
  "suhu_max": 25.0,
  "kelembaban_min": 40.0,
  "kelembaban_max": 60.0
}
```

---

## 🧪 Testing dengan Subscriber

### Opsi 1: MQTT Explorer (GUI - Recommended)

1. **Download**: [MQTT Explorer](http://mqtt-explorer.com/)
2. **Koneksi**:
   - Host: `broker.emqx.io`
   - Port: `1883`
3. **Subscribe**: `gudang/kimia/#`
4. **Verifikasi**:
   - ✅ Pesan `gudang/kimia/status` muncul langsung (Retained)
   - ✅ Pesan `gudang/kimia/suhu` muncul setiap 5 detik
   - ✅ Pesan `gudang/kimia/kelembaban` muncul setiap 5 detik
   - ✅ QoS = 2 untuk semua pesan

---

### Opsi 2: Mosquitto Client (Command Line)

```bash
# Install mosquitto-clients (Ubuntu/Debian)
sudo apt-get install mosquitto-clients

# Subscribe dengan wildcard
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v
```

**Output yang diharapkan:**
```
gudang/kimia/status {"device":"ESP32_ChemMonitor",...}
gudang/kimia/suhu {"value":22.5,"unit":"celsius",...}
gudang/kimia/kelembaban {"value":55.0,"unit":"percent",...}
```

---

### Opsi 3: Python Script

```python
import paho.mqtt.client as mqtt
import json

def on_connect(client, userdata, flags, rc):
    print(f"✓ Connected to broker (rc={rc})")
    client.subscribe("gudang/kimia/#", qos=2)
    print("✓ Subscribed to: gudang/kimia/#\n")

def on_message(client, userdata, msg):
    print("="*60)
    print(f"📡 Topik: {msg.topic}")
    print(f"🔒 QoS: {msg.qos}")
    print(f"📌 Retained: {msg.retain}")
    
    try:
        data = json.loads(msg.payload.decode())
        print(f"📦 Data: {json.dumps(data, indent=2)}")
    except:
        print(f"📦 Payload: {msg.payload.decode()}")
    
    print("="*60 + "\n")

client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

print("🔌 Connecting to broker.emqx.io...")
client.connect("broker.emqx.io", 1883, 60)
client.loop_forever()
```

**Jalankan:**
```bash
pip install paho-mqtt
python subscriber.py
```

---

### Opsi 4: Node.js Script

```javascript
const mqtt = require('mqtt');

const client = mqtt.connect('mqtt://broker.emqx.io:1883');

client.on('connect', () => {
    console.log('✓ Connected to broker');
    client.subscribe('gudang/kimia/#', { qos: 2 }, (err) => {
        if (!err) {
            console.log('✓ Subscribed to: gudang/kimia/#\n');
        }
    });
});

client.on('message', (topic, message, packet) => {
    console.log('='.repeat(60));
    console.log(`📡 Topik: ${topic}`);
    console.log(`🔒 QoS: ${packet.qos}`);
    console.log(`📌 Retained: ${packet.retain}`);
    
    try {
        const data = JSON.parse(message.toString());
        console.log(`📦 Data: ${JSON.stringify(data, null, 2)}`);
    } catch {
        console.log(`📦 Payload: ${message.toString()}`);
    }
    
    console.log('='.repeat(60) + '\n');
});
```

**Jalankan:**
```bash
npm install mqtt
node subscriber.js
```

---

## 📸 Screenshot Serial Monitor

Setelah simulasi berjalan, Serial Monitor akan menampilkan:

```
===========================================
Sistem Pemantauan Gudang Bahan Kimia
PT. ChemMonitor
===========================================

✓ Sensor DHT22 diinisialisasi

Menghubungkan ke WiFi: Wokwi-GUEST
....
WiFi terhubung!
IP Address: 192.168.1.100

Konfigurasi MQTT:
- Broker: broker.emqx.io
- Port: 1883
- Client ID: ESP32_ChemMonitor_Publisher
- QoS Level: 2 (Exactly Once)

Topik Publisher:
- gudang/kimia/suhu
- gudang/kimia/kelembaban
- gudang/kimia/status (Retained)

Subscriber Wildcard: gudang/kimia/#

===========================================

Menghubungkan ke MQTT Broker...Terhubung!
===========================================
RETAIN MESSAGE TERKIRIM!
Topik: gudang/kimia/status
QoS: 2
Retained: true
Pesan: {"device":"ESP32_ChemMonitor",...}
===========================================

--- Data Sensor ---
Suhu: 22.00 °C
Kelembaban: 50.00 %

✓ Data suhu terkirim
  Topik: gudang/kimia/suhu
  QoS: 2
  Pesan: {"value":22.0,"unit":"celsius",...}

✓ Data kelembaban terkirim
  Topik: gudang/kimia/kelembaban
  QoS: 2
  Pesan: {"value":50.0,"unit":"percent",...}
-------------------
```

---

## ⚠️ Kondisi Kritis

Sistem akan mendeteksi kondisi kritis jika:

| Parameter | Rentang Aman | Kondisi Kritis |
|-----------|--------------|----------------|
| Suhu | 15-25°C | < 15°C atau > 25°C |
| Kelembaban | 40-60% | < 40% atau > 60% |

Saat kondisi kritis terdeteksi:
- Status berubah menjadi `"CRITICAL"`
- Peringatan ditampilkan di Serial Monitor
- Pesan MQTT tetap dikirim dengan QoS 2

---

## 🔍 Troubleshooting

### ESP32 tidak terhubung ke WiFi
- **Solusi**: Di Wokwi, WiFi otomatis tersedia. Pastikan simulasi sudah dimulai.

### Gagal koneksi ke MQTT Broker
- **Penyebab**: Broker `broker.emqx.io` mungkin down
- **Solusi**: Ganti dengan broker alternatif:
  ```cpp
  const char* mqtt_server = "test.mosquitto.org";
  ```

### Sensor DHT22 menampilkan NaN
- **Penyebab**: Koneksi pin tidak benar atau sensor belum siap
- **Solusi**: 
  - Cek koneksi di `diagram.json`
  - Tunggu 2-3 detik setelah simulasi dimulai

### Subscriber tidak menerima Retain Message
- **Penyebab**: Publisher belum mengirim pesan status
- **Solusi**: Restart simulasi Publisher, tunggu hingga koneksi MQTT berhasil

### QoS tidak sesuai
- **Penyebab**: Buffer size tidak cukup
- **Solusi**: Sudah diatur di kode:
  ```cpp
  client.setBufferSize(512);
  ```

---

## 📚 Dokumentasi Lengkap

Untuk penjelasan detail tentang MQTT, QoS, Wildcard, dan Retain Message, lihat:
- **[MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)** - Dokumentasi teknis lengkap

---

## ✅ Checklist Implementasi

### Persyaratan Teknis:
- [x] Sensor DHT22 untuk suhu dan kelembaban
- [x] ESP32 sebagai Publisher
- [x] Protokol MQTT
- [x] Broker publik (EMQX)
- [x] Topik spesifik untuk suhu dan kelembaban
- [x] Wildcard subscription (`gudang/kimia/#`)
- [x] QoS Level 2 (Exactly Once)
- [x] Retain Message untuk status kalibrasi
- [x] Format data JSON terstruktur

### Output:
- [x] Kode program Wokwi lengkap (`sketch.ino`)
- [x] Konfigurasi diagram (`diagram.json`)
- [x] Simulasi berjalan dan terhubung ke broker
- [x] Log subscriber menunjukkan wildcard berfungsi
- [x] Retain message diterima saat subscribe
- [x] QoS 2 terkonfirmasi di log

---

## 🎓 Penjelasan Konsep

### 1. QoS Level 2 (Exactly Once)
- Pesan dijamin sampai **tepat satu kali**
- Menggunakan 4-way handshake (PUBLISH → PUBREC → PUBREL → PUBCOMP)
- Cocok untuk data kritis seperti suhu/kelembaban bahan kimia
- Tidak ada duplikasi atau kehilangan data

### 2. Retain Message
- Pesan disimpan di broker
- Subscriber baru langsung menerima pesan terakhir
- Digunakan untuk status/konfigurasi penting
- Flag `retained = true` saat publish

### 3. Wildcard Subscription
- `#` = multi-level wildcard (semua subtopik)
- `gudang/kimia/#` mencakup:
  - `gudang/kimia/suhu`
  - `gudang/kimia/kelembaban`
  - `gudang/kimia/status`
  - Dan semua topik lain di bawah `gudang/kimia/`

---

## 📞 Informasi Kontak

**PT. ChemMonitor**
- Email: support@chemmonitor.com
- Tim IoT: iot-team@chemmonitor.com
- Website: www.chemmonitor.com

---

## 📄 Lisensi

Proyek ini dibuat untuk keperluan praktik IoT.

---

## 🙏 Acknowledgments

- [Wokwi](https://wokwi.com) - Platform simulasi IoT
- [EMQX](https://www.emqx.com) - Public MQTT Broker
- [PubSubClient](https://pubsubclient.knolleary.net/) - Arduino MQTT Library
- [Adafruit](https://www.adafruit.com) - DHT Sensor Library

---

**Selamat Mencoba! 🚀**

Jika ada pertanyaan atau masalah, silakan buka issue atau hubungi tim support.
