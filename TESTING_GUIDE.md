# 🧪 Panduan Testing - Sistem Pemantauan Gudang Bahan Kimia

## PT. ChemMonitor

Panduan lengkap untuk testing Publisher dan Subscriber dengan berbagai metode.

---

## 📋 Daftar Isi

1. [Setup Publisher di Wokwi](#1-setup-publisher-di-wokwi)
2. [Testing dengan MQTT Explorer (GUI)](#2-testing-dengan-mqtt-explorer-gui)
3. [Testing dengan Mosquitto Client (CLI)](#3-testing-dengan-mosquitto-client-cli)
4. [Testing dengan Python Script](#4-testing-dengan-python-script)
5. [Testing dengan Node.js Script](#5-testing-dengan-nodejs-script)
6. [Verifikasi Hasil](#6-verifikasi-hasil)
7. [Troubleshooting](#7-troubleshooting)

---

## 1. Setup Publisher di Wokwi

### Langkah 1: Buka Wokwi
1. Kunjungi [https://wokwi.com](https://wokwi.com)
2. Login atau buat akun baru (gratis)

### Langkah 2: Buat Proyek Baru
1. Klik **New Project**
2. Pilih **ESP32**

### Langkah 3: Upload File
1. **Upload sketch.ino**:
   - Hapus kode default
   - Copy-paste isi file `sketch.ino`
   
2. **Upload diagram.json**:
   - Klik tab **diagram.json**
   - Hapus isi default
   - Copy-paste isi file `diagram.json`

### Langkah 4: Jalankan Simulasi
1. Klik tombol **Start Simulation** (▶️)
2. Tunggu hingga ESP32 boot up (~5 detik)
3. Buka **Serial Monitor** (ikon terminal di bawah)

### Langkah 5: Verifikasi Publisher
Pastikan Serial Monitor menampilkan:
```
✓ Sensor DHT22 diinisialisasi
WiFi terhubung!
Menghubungkan ke MQTT Broker...Terhubung!
RETAIN MESSAGE TERKIRIM!
✓ Data suhu terkirim
✓ Data kelembaban terkirim
```

✅ **Publisher siap!** Sekarang lanjut ke testing Subscriber.

---

## 2. Testing dengan MQTT Explorer (GUI)

### ⭐ Metode Paling Mudah - Recommended untuk Pemula

### Instalasi
1. Download dari [http://mqtt-explorer.com/](http://mqtt-explorer.com/)
2. Install sesuai OS Anda (Windows/Mac/Linux)

### Konfigurasi Koneksi
1. Buka MQTT Explorer
2. Klik **+ Connections**
3. Isi konfigurasi:
   ```
   Name:     ChemMonitor
   Protocol: mqtt://
   Host:     broker.emqx.io
   Port:     1883
   ```
4. Klik **CONNECT**

### Subscribe ke Topik
1. Setelah terhubung, lihat panel kiri
2. Cari folder **gudang** → **kimia**
3. Anda akan melihat 3 topik:
   - ✅ `suhu`
   - ✅ `kelembaban`
   - ✅ `status` (dengan ikon 📌 = Retained)

### Verifikasi
- [x] Topik `status` muncul **langsung** setelah koneksi (Retained Message)
- [x] Topik `suhu` update setiap 5 detik
- [x] Topik `kelembaban` update setiap 5 detik
- [x] Klik topik untuk melihat payload JSON
- [x] QoS ditampilkan sebagai **2**

### Screenshot yang Diharapkan
```
gudang/
  └─ kimia/
      ├─ suhu (QoS: 2)
      │   └─ {"value":22.5,"unit":"celsius",...}
      ├─ kelembaban (QoS: 2)
      │   └─ {"value":55.0,"unit":"percent",...}
      └─ status (QoS: 2, Retained 📌)
          └─ {"device":"ESP32_ChemMonitor",...}
```

---

## 3. Testing dengan Mosquitto Client (CLI)

### Instalasi

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install mosquitto-clients
```

**macOS:**
```bash
brew install mosquitto
```

**Fedora/RHEL:**
```bash
sudo dnf install mosquitto
```

**Windows:**
Download dari [https://mosquitto.org/download/](https://mosquitto.org/download/)

### Metode 1: Subscribe Manual

```bash
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v
```

**Parameter:**
- `-h`: Host broker
- `-t`: Topik dengan wildcard
- `-q`: QoS level (2)
- `-v`: Verbose (tampilkan topik)

**Output yang Diharapkan:**
```
gudang/kimia/status {"device":"ESP32_ChemMonitor",...}
gudang/kimia/suhu {"value":22.5,"unit":"celsius",...}
gudang/kimia/kelembaban {"value":55.0,"unit":"percent",...}
gudang/kimia/suhu {"value":22.3,"unit":"celsius",...}
gudang/kimia/kelembaban {"value":54.8,"unit":"percent",...}
```

### Metode 2: Menggunakan Script

```bash
# Berikan permission execute
chmod +x subscriber_mosquitto.sh

# Jalankan script
./subscriber_mosquitto.sh
```

**Output:**
```
======================================================================
Sistem Pemantauan Gudang Bahan Kimia - Subscriber
PT. ChemMonitor
======================================================================

✓ mosquitto_sub ditemukan

Konfigurasi:
  Broker: broker.emqx.io
  Port:   1883
  Topik:  gudang/kimia/#
  QoS:    2

✓ Berlangganan topik: gudang/kimia/#
⏳ Menunggu pesan... (Tekan Ctrl+C untuk berhenti)

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
📡 PESAN DITERIMA
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
⏰ Waktu:    02:30:45 PM
📍 Topik:    gudang/kimia/status
🔒 QoS:      2
📦 Payload:  {"device":"ESP32_ChemMonitor",...}
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
```

### Verifikasi
- [x] Pesan pertama adalah `gudang/kimia/status` (Retained)
- [x] Pesan `suhu` dan `kelembaban` muncul setiap 5 detik
- [x] Semua pesan menggunakan QoS 2
- [x] Format JSON valid

---

## 4. Testing dengan Python Script

### Instalasi Dependencies

```bash
# Install pip jika belum ada
sudo apt-get install python3-pip  # Ubuntu/Debian
brew install python3              # macOS

# Install paho-mqtt
pip install paho-mqtt

# Atau menggunakan requirements.txt
pip install -r requirements.txt
```

### Jalankan Subscriber

```bash
python3 subscriber_python.py
```

### Output yang Diharapkan

```
======================================================================
Sistem Pemantauan Gudang Bahan Kimia - Subscriber
PT. ChemMonitor
======================================================================

🔌 Menghubungkan ke broker.emqx.io:1883...
✓ Terhubung ke broker MQTT
  Broker: broker.emqx.io
  Port: 1883
  QoS: 2

✓ Berlangganan topik: gudang/kimia/#
⏳ Menunggu pesan...

======================================================================
📡 PESAN DITERIMA
----------------------------------------------------------------------
⏰ Waktu: 2025-11-10 14:30:45
📍 Topik: gudang/kimia/status
🔒 QoS: 2
📌 Retained: TRUE ⭐
----------------------------------------------------------------------
  🔧 Device: ESP32_ChemMonitor
  📅 Kalibrasi Terakhir: 2025-11-10
  ⚙️  Status Sensor: NORMAL
  🌡️  Batas Suhu: 15.0°C - 25.0°C
  💧 Batas Kelembaban: 40.0% - 60.0%

📦 Data JSON:
{
  "device": "ESP32_ChemMonitor",
  "last_calibration": "2025-11-10",
  "sensor_status": "NORMAL",
  "suhu_min": 15.0,
  "suhu_max": 25.0,
  "kelembaban_min": 40.0,
  "kelembaban_max": 60.0
}
======================================================================

======================================================================
📡 PESAN DITERIMA
----------------------------------------------------------------------
⏰ Waktu: 2025-11-10 14:30:50
📍 Topik: gudang/kimia/suhu
🔒 QoS: 2
📌 Retained: False
----------------------------------------------------------------------
  🌡️  Suhu: 22.5°C
  📊 Status: NORMAL

📦 Data JSON:
{
  "value": 22.5,
  "unit": "celsius",
  "status": "NORMAL",
  "timestamp": 12345678
}
======================================================================
```

### Fitur Python Script
- ✅ Warna terminal untuk readability
- ✅ Parsing JSON otomatis
- ✅ Deteksi Retained Message
- ✅ Format output yang rapi
- ✅ Timestamp lokal
- ✅ Status NORMAL/CRITICAL dengan warna

### Verifikasi
- [x] Koneksi berhasil
- [x] Subscribe dengan wildcard `gudang/kimia/#`
- [x] Menerima Retained Message pertama kali
- [x] Menerima data suhu dan kelembaban setiap 5 detik
- [x] QoS = 2 untuk semua pesan
- [x] JSON parsing berhasil

---

## 5. Testing dengan Node.js Script

### Instalasi Dependencies

```bash
# Install Node.js jika belum ada
# Ubuntu/Debian:
curl -fsSL https://deb.nodesource.com/setup_20.x | sudo -E bash -
sudo apt-get install -y nodejs

# macOS:
brew install node

# Verifikasi instalasi
node --version
npm --version

# Install dependencies
npm install

# Atau install manual
npm install mqtt
```

### Jalankan Subscriber

```bash
node subscriber_nodejs.js

# Atau menggunakan npm script
npm start
```

### Output yang Diharapkan

```
======================================================================
Sistem Pemantauan Gudang Bahan Kimia - Subscriber
PT. ChemMonitor
======================================================================

🔌 Menghubungkan ke mqtt://broker.emqx.io:1883...
✓ Terhubung ke broker MQTT
  Broker: mqtt://broker.emqx.io:1883
  QoS: 2

✓ Berlangganan topik: gudang/kimia/#
⏳ Menunggu pesan...

======================================================================
📡 PESAN DITERIMA
----------------------------------------------------------------------
⏰ Waktu: 10/11/2025, 14:30:45
📍 Topik: gudang/kimia/status
🔒 QoS: 2
📌 Retained: TRUE ⭐
----------------------------------------------------------------------
  🔧 Device: ESP32_ChemMonitor
  📅 Kalibrasi Terakhir: 2025-11-10
  ⚙️  Status Sensor: NORMAL
  🌡️  Batas Suhu: 15°C - 25°C
  💧 Batas Kelembaban: 40% - 60%

📦 Data JSON:
{
  "device": "ESP32_ChemMonitor",
  "last_calibration": "2025-11-10",
  "sensor_status": "NORMAL",
  "suhu_min": 15,
  "suhu_max": 25,
  "kelembaban_min": 40,
  "kelembaban_max": 60
}
======================================================================
```

### Fitur Node.js Script
- ✅ Warna terminal untuk readability
- ✅ Parsing JSON otomatis
- ✅ Deteksi Retained Message
- ✅ Format output yang rapi
- ✅ Auto-reconnect jika terputus
- ✅ Error handling

### Verifikasi
- [x] Koneksi berhasil
- [x] Subscribe dengan wildcard `gudang/kimia/#`
- [x] Menerima Retained Message pertama kali
- [x] Menerima data suhu dan kelembaban setiap 5 detik
- [x] QoS = 2 untuk semua pesan
- [x] JSON parsing berhasil

---

## 6. Verifikasi Hasil

### Checklist Lengkap

#### Publisher (ESP32 di Wokwi)
- [ ] ESP32 boot up berhasil
- [ ] WiFi terhubung (IP address ditampilkan)
- [ ] Koneksi ke broker MQTT berhasil
- [ ] Sensor DHT22 membaca data (tidak NaN)
- [ ] Retain Message terkirim saat koneksi pertama
- [ ] Data suhu terkirim setiap 5 detik
- [ ] Data kelembaban terkirim setiap 5 detik
- [ ] Serial Monitor menampilkan log lengkap
- [ ] Tidak ada error di Serial Monitor

#### Subscriber (Semua Metode)
- [ ] Koneksi ke broker berhasil
- [ ] Subscribe menggunakan wildcard `gudang/kimia/#`
- [ ] Menerima pesan `gudang/kimia/status` **langsung** setelah subscribe
- [ ] Flag Retained = TRUE untuk pesan status
- [ ] Menerima pesan `gudang/kimia/suhu` setiap 5 detik
- [ ] Menerima pesan `gudang/kimia/kelembaban` setiap 5 detik
- [ ] QoS = 2 untuk semua pesan
- [ ] Format JSON valid dan dapat di-parse
- [ ] Timestamp sesuai

### Verifikasi Wildcard Subscription

**Test 1: Subscribe dengan Wildcard**
```bash
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v
```
✅ Harus menerima pesan dari `suhu`, `kelembaban`, dan `status`

**Test 2: Subscribe Tanpa Wildcard (Hanya Suhu)**
```bash
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/suhu" -q 2 -v
```
✅ Hanya menerima pesan dari `suhu`

**Test 3: Subscribe Tanpa Wildcard (Hanya Kelembaban)**
```bash
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/kelembaban" -q 2 -v
```
✅ Hanya menerima pesan dari `kelembaban`

### Verifikasi QoS Level 2

**Cara 1: Lihat di MQTT Explorer**
- Klik pada pesan
- Lihat property **QoS**
- Harus menampilkan **2**

**Cara 2: Lihat di Log Subscriber**
- Python/Node.js script menampilkan QoS
- Harus menampilkan **QoS: 2**

**Cara 3: Lihat di Serial Monitor Publisher**
- Log menampilkan "QoS: 2"
- Konfirmasi pengiriman berhasil

### Verifikasi Retain Message

**Test 1: Subscribe Baru**
1. Matikan semua subscriber
2. Tunggu 30 detik
3. Jalankan subscriber baru
4. ✅ Pesan `gudang/kimia/status` harus muncul **langsung**

**Test 2: Restart Publisher**
1. Stop simulasi Wokwi
2. Start simulasi lagi
3. ✅ Retain Message dikirim ulang saat koneksi

**Test 3: Cek Flag Retained**
- MQTT Explorer: Ikon 📌 pada topik `status`
- Python/Node.js: `Retained: TRUE ⭐`
- Mosquitto: Pesan pertama yang diterima

---

## 7. Troubleshooting

### Problem 1: Publisher tidak terhubung ke WiFi

**Gejala:**
```
Menghubungkan ke WiFi: Wokwi-GUEST
...................
```

**Solusi:**
- Restart simulasi Wokwi
- Cek koneksi internet Anda
- WiFi di Wokwi otomatis, tidak perlu konfigurasi

---

### Problem 2: Gagal koneksi ke MQTT Broker

**Gejala:**
```
Menghubungkan ke MQTT Broker...Gagal, rc=-2
```

**Solusi:**
1. Cek apakah `broker.emqx.io` down:
   ```bash
   ping broker.emqx.io
   ```

2. Ganti dengan broker alternatif di `sketch.ino`:
   ```cpp
   const char* mqtt_server = "test.mosquitto.org";
   ```

3. Restart simulasi

---

### Problem 3: Sensor DHT22 menampilkan NaN

**Gejala:**
```
Suhu: nan °C
Kelembaban: nan %
Gagal membaca dari sensor DHT22!
```

**Solusi:**
1. Cek koneksi di `diagram.json`:
   ```json
   ["dht1:SDA", "esp:D15", "green", ["v0"]]
   ```

2. Restart simulasi
3. Tunggu 2-3 detik untuk sensor warming up

---

### Problem 4: Subscriber tidak menerima Retain Message

**Gejala:**
- Subscriber tidak menerima pesan `gudang/kimia/status` saat pertama kali subscribe

**Solusi:**
1. Pastikan Publisher sudah mengirim Retain Message:
   - Cek Serial Monitor Publisher
   - Harus ada log "RETAIN MESSAGE TERKIRIM!"

2. Restart Publisher untuk mengirim ulang

3. Verifikasi di MQTT Explorer:
   - Topik `status` harus ada ikon 📌

---

### Problem 5: QoS tidak sesuai (bukan 2)

**Gejala:**
- QoS ditampilkan sebagai 0 atau 1

**Solusi:**
1. Cek kode Publisher:
   ```cpp
   int qos = 2;
   client.publish(topic, message, retained);
   ```

2. Pastikan buffer size cukup:
   ```cpp
   client.setBufferSize(512);
   ```

3. Cek subscriber juga menggunakan QoS 2:
   ```python
   client.subscribe("gudang/kimia/#", qos=2)
   ```

---

### Problem 6: Wildcard tidak berfungsi

**Gejala:**
- Subscriber hanya menerima satu topik

**Solusi:**
1. Pastikan menggunakan `#` bukan `*`:
   - ✅ Benar: `gudang/kimia/#`
   - ❌ Salah: `gudang/kimia/*`

2. Cek apakah subscribe berhasil:
   ```python
   client.subscribe("gudang/kimia/#", qos=2)
   ```

3. Test dengan mosquitto_sub:
   ```bash
   mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v
   ```

---

### Problem 7: Data tidak update setiap 5 detik

**Gejala:**
- Data hanya dikirim sekali atau tidak teratur

**Solusi:**
1. Cek interval di `sketch.ino`:
   ```cpp
   const long interval = 5000; // 5 detik
   ```

2. Pastikan loop berjalan:
   ```cpp
   void loop() {
     if (!client.connected()) {
       reconnect();
     }
     client.loop();  // PENTING!
     
     unsigned long now = millis();
     if (now - lastMsg > interval) {
       lastMsg = now;
       publishSensorData();
     }
   }
   ```

3. Cek Serial Monitor untuk error

---

### Problem 8: JSON parsing error

**Gejala:**
```
✗ Gagal parse JSON
Raw Payload: ...
```

**Solusi:**
1. Cek format JSON di Publisher:
   ```cpp
   String message = "{";
   message += "\"value\":" + String(value) + ",";
   message += "\"unit\":\"celsius\"";
   message += "}";
   ```

2. Test JSON di [jsonlint.com](https://jsonlint.com/)

3. Pastikan tidak ada karakter escape yang salah

---

### Problem 9: Subscriber Python/Node.js tidak jalan

**Gejala:**
```
ModuleNotFoundError: No module named 'paho'
```

**Solusi Python:**
```bash
pip install paho-mqtt
# atau
pip3 install paho-mqtt
```

**Solusi Node.js:**
```bash
npm install mqtt
# atau
npm install
```

---

### Problem 10: Permission denied (Linux/Mac)

**Gejala:**
```
bash: ./subscriber_mosquitto.sh: Permission denied
```

**Solusi:**
```bash
chmod +x subscriber_mosquitto.sh
chmod +x subscriber_python.py
```

---

## 📊 Tabel Perbandingan Metode Testing

| Metode | Kemudahan | Fitur | Platform | Recommended |
|--------|-----------|-------|----------|-------------|
| MQTT Explorer | ⭐⭐⭐⭐⭐ | GUI, Visual, Retained flag | Win/Mac/Linux | ✅ Pemula |
| Mosquitto CLI | ⭐⭐⭐ | Lightweight, Fast | Win/Mac/Linux | ✅ Advanced |
| Python Script | ⭐⭐⭐⭐ | Customizable, Warna | Win/Mac/Linux | ✅ Developer |
| Node.js Script | ⭐⭐⭐⭐ | Modern, Async | Win/Mac/Linux | ✅ Developer |

---

## 📸 Screenshot yang Harus Dikumpulkan

### 1. Wokwi Simulation
- Screenshot simulasi ESP32 + DHT22 berjalan
- Serial Monitor menampilkan log lengkap

### 2. Subscriber Output
- Screenshot salah satu subscriber (MQTT Explorer/CLI/Script)
- Menampilkan:
  - Topik wildcard `gudang/kimia/#`
  - Pesan `status` dengan Retained = TRUE
  - Pesan `suhu` dan `kelembaban` dengan QoS = 2
  - Format JSON yang valid

### 3. Verifikasi QoS
- Screenshot yang menunjukkan QoS = 2

### 4. Verifikasi Retain Message
- Screenshot subscriber baru yang langsung menerima pesan `status`

---

## ✅ Checklist Akhir

Sebelum submit, pastikan:

- [ ] Publisher berjalan di Wokwi tanpa error
- [ ] Subscriber berhasil menerima semua pesan
- [ ] Wildcard `gudang/kimia/#` berfungsi
- [ ] QoS = 2 untuk semua pesan
- [ ] Retain Message diterima saat subscribe pertama kali
- [ ] Format JSON valid
- [ ] Screenshot lengkap
- [ ] Dokumentasi lengkap

---

## 📞 Support

Jika masih ada masalah:
1. Cek [MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)
2. Cek [README.md](README.md)
3. Hubungi: iot-team@chemmonitor.com

---

**Selamat Testing! 🚀**

PT. ChemMonitor - Sistem Pemantauan Gudang Bahan Kimia
