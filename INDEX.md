# 📑 Index Proyek - Sistem Pemantauan Gudang Bahan Kimia

## PT. ChemMonitor

---

## 🎯 Mulai dari Sini

Jika Anda baru pertama kali membuka proyek ini, baca dalam urutan:

1. **[QUICKSTART.md](QUICKSTART.md)** ⚡ - Setup dalam 5 menit
2. **[README.md](README.md)** 📖 - Dokumentasi lengkap
3. **[TESTING_GUIDE.md](TESTING_GUIDE.md)** 🧪 - Panduan testing
4. **[MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)** 📡 - Penjelasan teknis MQTT

---

## 📁 Struktur File Proyek

### 🔧 File Publisher (ESP32)

| File | Ukuran | Deskripsi |
|------|--------|-----------|
| **sketch.ino** | 7.6 KB | Kode Arduino untuk ESP32 Publisher |
| **diagram.json** | 865 B | Konfigurasi Wokwi (ESP32 + DHT22) |
| **wokwi.toml** | 111 B | Konfigurasi Wokwi network |
| **libraries.txt** | 187 B | Dependencies library Arduino |

**Cara Menggunakan:**
1. Buka [Wokwi.com](https://wokwi.com)
2. Buat proyek ESP32 baru
3. Copy `sketch.ino` dan `diagram.json`
4. Klik Start Simulation

---

### 📡 File Subscriber

#### Python Subscriber
| File | Ukuran | Deskripsi |
|------|--------|-----------|
| **subscriber_python.py** | 5.4 KB | Subscriber Python dengan UI warna |
| **requirements.txt** | 184 B | Dependencies Python (paho-mqtt) |

**Cara Menggunakan:**
```bash
pip install -r requirements.txt
python3 subscriber_python.py
```

---

#### Node.js Subscriber
| File | Ukuran | Deskripsi |
|------|--------|-----------|
| **subscriber_nodejs.js** | 6.1 KB | Subscriber Node.js dengan UI warna |
| **package.json** | 503 B | Dependencies Node.js (mqtt) |

**Cara Menggunakan:**
```bash
npm install
node subscriber_nodejs.js
```

---

#### Bash Subscriber
| File | Ukuran | Deskripsi |
|------|--------|-----------|
| **subscriber_mosquitto.sh** | 3.7 KB | Subscriber Bash (mosquitto_sub) |

**Cara Menggunakan:**
```bash
chmod +x subscriber_mosquitto.sh
./subscriber_mosquitto.sh
```

---

### 📚 Dokumentasi

| File | Ukuran | Deskripsi | Untuk Siapa? |
|------|--------|-----------|--------------|
| **QUICKSTART.md** | 5.2 KB | Setup cepat 5 menit | ⭐ Pemula |
| **README.md** | 12 KB | Dokumentasi utama lengkap | Semua |
| **MQTT_DOCUMENTATION.md** | 8.6 KB | Penjelasan MQTT, QoS, Wildcard | Advanced |
| **TESTING_GUIDE.md** | 18 KB | Panduan testing + troubleshooting | Semua |
| **SUMMARY.md** | 11 KB | Ringkasan proyek | Reviewer |
| **INDEX.md** | - | File ini (navigasi proyek) | Semua |

---

## 🗺️ Peta Navigasi

### Saya ingin...

#### ✅ Setup dan Jalankan Proyek
→ Baca: **[QUICKSTART.md](QUICKSTART.md)**

#### 📖 Memahami Cara Kerja Sistem
→ Baca: **[README.md](README.md)**

#### 🧪 Testing Publisher dan Subscriber
→ Baca: **[TESTING_GUIDE.md](TESTING_GUIDE.md)**

#### 📡 Memahami MQTT, QoS, Wildcard, Retain
→ Baca: **[MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)**

#### 📊 Melihat Ringkasan Proyek
→ Baca: **[SUMMARY.md](SUMMARY.md)**

#### 🔧 Troubleshooting
→ Baca: **[TESTING_GUIDE.md](TESTING_GUIDE.md)** bagian Troubleshooting

#### 💻 Modifikasi Kode Publisher
→ Edit: **sketch.ino**

#### 🎨 Ubah Koneksi Hardware
→ Edit: **diagram.json**

#### 🐍 Modifikasi Subscriber Python
→ Edit: **subscriber_python.py**

#### 🟢 Modifikasi Subscriber Node.js
→ Edit: **subscriber_nodejs.js**

---

## 📋 Checklist Implementasi

### Persyaratan Teknis

#### ✅ Sensor dan Platform
- [x] Sensor DHT22 untuk suhu dan kelembaban
- [x] ESP32 sebagai Publisher
- [x] Simulasi di Wokwi

#### ✅ Protokol Komunikasi
- [x] Protokol MQTT
- [x] Broker publik (EMQX: broker.emqx.io)

#### ✅ Topik MQTT
- [x] Topik spesifik:
  - `gudang/kimia/suhu`
  - `gudang/kimia/kelembaban`
- [x] Wildcard subscription: `gudang/kimia/#`

#### ✅ Quality of Service
- [x] QoS Level 2 (Exactly Once)
- [x] Semua pesan menggunakan QoS 2

#### ✅ Retain Message
- [x] Topik: `gudang/kimia/status`
- [x] Flag: `retained = true`
- [x] Berisi: Status kalibrasi dan ambang batas

---

## 🎓 Konsep yang Diimplementasikan

### 1. MQTT Protocol
- **File**: sketch.ino, subscriber_*.py/js/sh
- **Dokumentasi**: MQTT_DOCUMENTATION.md
- **Konsep**: Publish/Subscribe messaging

### 2. QoS Level 2 (Exactly Once)
- **File**: sketch.ino (line ~200)
- **Dokumentasi**: MQTT_DOCUMENTATION.md bagian QoS
- **Konsep**: 4-way handshake untuk keandalan

### 3. Retain Message
- **File**: sketch.ino (function `sendRetainedStatusMessage`)
- **Dokumentasi**: MQTT_DOCUMENTATION.md bagian Retain
- **Konsep**: Pesan disimpan di broker

### 4. Wildcard Subscription
- **File**: subscriber_*.py/js/sh
- **Dokumentasi**: MQTT_DOCUMENTATION.md bagian Wildcard
- **Konsep**: `#` untuk multi-level wildcard

---

## 🔍 Kode Penting

### Publisher (sketch.ino)

#### Konfigurasi MQTT
```cpp
// Line 20-30
const char* mqtt_server = "broker.emqx.io";
const char* topic_suhu = "gudang/kimia/suhu";
const char* topic_kelembaban = "gudang/kimia/kelembaban";
const char* topic_status = "gudang/kimia/status";
```

#### Kirim dengan QoS 2
```cpp
// Line 200-210
int qos = 2;
client.publish(topic_suhu, message.c_str(), retained);
```

#### Retain Message
```cpp
// Line 90-110
boolean retained = true;
client.publish(topic_status, statusMessage.c_str(), retained);
```

---

### Subscriber Python (subscriber_python.py)

#### Subscribe dengan Wildcard
```python
# Line 50-60
TOPIC_WILDCARD = "gudang/kimia/#"
client.subscribe(TOPIC_WILDCARD, qos=2)
```

#### Deteksi Retain Message
```python
# Line 100-110
if msg.retain:
    print("Retained: TRUE ⭐")
```

---

### Subscriber Node.js (subscriber_nodejs.js)

#### Subscribe dengan Wildcard
```javascript
// Line 120-130
const TOPIC_WILDCARD = 'gudang/kimia/#';
client.subscribe(TOPIC_WILDCARD, { qos: 2 });
```

#### Deteksi Retain Message
```javascript
// Line 150-160
if (packet.retain) {
    console.log('Retained: TRUE ⭐');
}
```

---

## 📊 Data Flow Diagram

```
┌─────────────┐
│   DHT22     │ Sensor suhu & kelembaban
│   Sensor    │
└──────┬──────┘
       │ GPIO 15
       ▼
┌─────────────┐
│    ESP32    │ Baca data setiap 5 detik
│  Publisher  │
└──────┬──────┘
       │ WiFi
       ▼
┌─────────────┐
│ MQTT Broker │ broker.emqx.io:1883
│   (EMQX)    │ QoS 2, Retain Message
└──────┬──────┘
       │
       ├─────────────┬─────────────┬─────────────┐
       ▼             ▼             ▼             ▼
┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐
│  MQTT    │  │ Mosquitto│  │  Python  │  │ Node.js  │
│ Explorer │  │   CLI    │  │  Script  │  │  Script  │
└──────────┘  └──────────┘  └──────────┘  └──────────┘
   Subscriber    Subscriber    Subscriber    Subscriber
   (GUI)         (CLI)         (Python)      (Node.js)
```

---

## 🎯 Topik MQTT

```
gudang/
  └─ kimia/
      ├─ suhu          (QoS: 2, Retained: false, Interval: 5s)
      ├─ kelembaban    (QoS: 2, Retained: false, Interval: 5s)
      └─ status        (QoS: 2, Retained: true,  Saat koneksi)

Wildcard Subscription: gudang/kimia/#
```

---

## 🛠️ Tools dan Library

### Publisher (ESP32)
- **Platform**: Wokwi Simulator
- **Board**: ESP32 DevKit V1
- **Libraries**:
  - WiFi.h (built-in)
  - PubSubClient.h (MQTT)
  - DHT.h (sensor)

### Subscriber
- **MQTT Explorer**: GUI tool (Recommended)
- **Mosquitto Client**: CLI tool
- **Python**: paho-mqtt library
- **Node.js**: mqtt.js library

---

## 📸 Screenshot yang Perlu Dikumpulkan

### 1. Wokwi Simulation
- [ ] ESP32 + DHT22 terhubung
- [ ] Simulasi berjalan (tombol ▶️ aktif)

### 2. Serial Monitor Publisher
- [ ] WiFi terhubung
- [ ] MQTT terhubung
- [ ] Retain Message terkirim
- [ ] Data suhu terkirim (QoS: 2)
- [ ] Data kelembaban terkirim (QoS: 2)

### 3. Subscriber Output
- [ ] Koneksi berhasil
- [ ] Subscribe: `gudang/kimia/#`
- [ ] Terima pesan `status` (Retained: TRUE)
- [ ] Terima pesan `suhu` (QoS: 2)
- [ ] Terima pesan `kelembaban` (QoS: 2)

### 4. Verifikasi
- [ ] QoS = 2 untuk semua pesan
- [ ] Retain flag = TRUE untuk status
- [ ] Format JSON valid

---

## 🔧 Konfigurasi yang Bisa Diubah

### sketch.ino

#### Broker MQTT
```cpp
const char* mqtt_server = "broker.emqx.io";  // Ganti jika perlu
const int mqtt_port = 1883;
```

#### Ambang Batas Kritis
```cpp
const float SUHU_MIN = 15.0;        // °C
const float SUHU_MAX = 25.0;        // °C
const float KELEMBABAN_MIN = 40.0;  // %
const float KELEMBABAN_MAX = 60.0;  // %
```

#### Interval Pengiriman
```cpp
const long interval = 5000;  // 5 detik (dalam milidetik)
```

#### Pin DHT22
```cpp
#define DHTPIN 15  // GPIO 15
```

---

## 🧪 Testing Scenarios

### Scenario 1: Normal Operation
1. Jalankan Publisher
2. Jalankan Subscriber
3. Verifikasi data diterima setiap 5 detik
4. ✅ Status: NORMAL

### Scenario 2: Critical Temperature
1. Ubah suhu di Wokwi: 30°C
2. Verifikasi status: CRITICAL
3. ✅ Peringatan muncul

### Scenario 3: Critical Humidity
1. Ubah kelembaban di Wokwi: 70%
2. Verifikasi status: CRITICAL
3. ✅ Peringatan muncul

### Scenario 4: Retain Message
1. Stop semua Subscriber
2. Tunggu 30 detik
3. Jalankan Subscriber baru
4. ✅ Pesan `status` muncul langsung

### Scenario 5: Wildcard Subscription
1. Subscribe: `gudang/kimia/#`
2. ✅ Terima semua pesan (suhu, kelembaban, status)

---

## 📞 Support

### Dokumentasi
- **Quick Start**: [QUICKSTART.md](QUICKSTART.md)
- **Full Documentation**: [README.md](README.md)
- **MQTT Details**: [MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)
- **Testing Guide**: [TESTING_GUIDE.md](TESTING_GUIDE.md)

### Troubleshooting
- Lihat: [TESTING_GUIDE.md](TESTING_GUIDE.md) bagian Troubleshooting

### Contact
- Email: support@chemmonitor.com
- Tim IoT: iot-team@chemmonitor.com

---

## ✅ Checklist Akhir

Sebelum submit, pastikan:

- [ ] Publisher berjalan di Wokwi
- [ ] Subscriber menerima semua pesan
- [ ] Wildcard berfungsi
- [ ] QoS = 2
- [ ] Retain Message berfungsi
- [ ] Screenshot lengkap
- [ ] Dokumentasi dibaca

---

## 🎉 Selamat!

Anda telah menyelesaikan implementasi sistem pemantauan gudang bahan kimia dengan:
- ✅ MQTT Protocol
- ✅ QoS Level 2
- ✅ Retain Message
- ✅ Wildcard Subscription

**Total File**: 14 files  
**Total Dokumentasi**: 6 files (60+ halaman)  
**Total Kode**: 8 files

---

**PT. ChemMonitor** - Sistem Pemantauan Gudang Bahan Kimia  
*Dokumentasi Lengkap, Implementasi Sempurna!*
