# ⚡ Quick Start Guide - 5 Menit Setup

## Sistem Pemantauan Gudang Bahan Kimia - PT. ChemMonitor

Panduan cepat untuk menjalankan Publisher dan Subscriber dalam 5 menit!

---

## 🚀 Langkah 1: Setup Publisher (2 menit)

### A. Buka Wokwi
1. Kunjungi: **https://wokwi.com**
2. Login atau buat akun (gratis)

### B. Buat Proyek
1. Klik **New Project** → **ESP32**

### C. Upload File
1. **Tab sketch.ino**:
   - Hapus semua kode default
   - Copy-paste isi file `sketch.ino`

2. **Tab diagram.json**:
   - Klik tab **diagram.json**
   - Hapus semua isi default
   - Copy-paste isi file `diagram.json`

### D. Jalankan
1. Klik **Start Simulation** (▶️)
2. Buka **Serial Monitor** (ikon terminal)
3. Tunggu hingga muncul:
   ```
   ✓ Terhubung ke MQTT Broker
   RETAIN MESSAGE TERKIRIM!
   ✓ Data suhu terkirim
   ✓ Data kelembaban terkirim
   ```

✅ **Publisher siap!**

---

## 🎯 Langkah 2: Testing Subscriber (3 menit)

### Pilih salah satu metode:

---

### 🌟 Metode 1: MQTT Explorer (Paling Mudah)

**Instalasi:**
1. Download: http://mqtt-explorer.com/
2. Install sesuai OS Anda

**Setup:**
1. Buka MQTT Explorer
2. Klik **+ Connections**
3. Isi:
   - Name: `ChemMonitor`
   - Host: `broker.emqx.io`
   - Port: `1883`
4. Klik **CONNECT**

**Verifikasi:**
- Lihat folder `gudang` → `kimia`
- Harus ada 3 topik:
  - ✅ `suhu` (update setiap 5 detik)
  - ✅ `kelembaban` (update setiap 5 detik)
  - ✅ `status` (dengan ikon 📌 = Retained)

✅ **Selesai!**

---

### 💻 Metode 2: Command Line (Mosquitto)

**Instalasi:**
```bash
# Ubuntu/Debian
sudo apt-get install mosquitto-clients

# macOS
brew install mosquitto
```

**Jalankan:**
```bash
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v
```

**Output yang diharapkan:**
```
gudang/kimia/status {"device":"ESP32_ChemMonitor",...}
gudang/kimia/suhu {"value":22.5,...}
gudang/kimia/kelembaban {"value":55.0,...}
```

✅ **Selesai!**

---

### 🐍 Metode 3: Python Script

**Instalasi:**
```bash
pip install paho-mqtt
```

**Jalankan:**
```bash
python3 subscriber_python.py
```

**Output:**
```
✓ Terhubung ke broker MQTT
✓ Berlangganan topik: gudang/kimia/#
⏳ Menunggu pesan...

📡 PESAN DITERIMA
📍 Topik: gudang/kimia/status
🔒 QoS: 2
📌 Retained: TRUE ⭐
```

✅ **Selesai!**

---

### 🟢 Metode 4: Node.js Script

**Instalasi:**
```bash
npm install mqtt
```

**Jalankan:**
```bash
node subscriber_nodejs.js
```

**Output:**
```
✓ Terhubung ke broker MQTT
✓ Berlangganan topik: gudang/kimia/#
⏳ Menunggu pesan...

📡 PESAN DITERIMA
📍 Topik: gudang/kimia/status
🔒 QoS: 2
📌 Retained: TRUE ⭐
```

✅ **Selesai!**

---

## ✅ Verifikasi Cepat

Pastikan Anda melihat:

### Di Publisher (Serial Monitor Wokwi):
- [x] WiFi terhubung
- [x] MQTT terhubung
- [x] Retain Message terkirim
- [x] Data suhu terkirim setiap 5 detik
- [x] Data kelembaban terkirim setiap 5 detik

### Di Subscriber:
- [x] Koneksi berhasil
- [x] Menerima pesan `gudang/kimia/status` **langsung** (Retained)
- [x] Menerima pesan `gudang/kimia/suhu` setiap 5 detik
- [x] Menerima pesan `gudang/kimia/kelembaban` setiap 5 detik
- [x] QoS = 2 untuk semua pesan

---

## 🎮 Testing Interaktif

### Ubah Nilai Sensor di Wokwi:
1. Klik sensor **DHT22** di diagram
2. Ubah nilai:
   - Temperature: `30` (akan trigger CRITICAL)
   - Humidity: `70` (akan trigger CRITICAL)
3. Lihat perubahan di Subscriber

### Verifikasi Retain Message:
1. Stop semua Subscriber
2. Tunggu 30 detik
3. Jalankan Subscriber baru
4. ✅ Pesan `gudang/kimia/status` harus muncul **langsung**

### Verifikasi Wildcard:
1. Subscribe ke `gudang/kimia/#` → Terima semua pesan ✅
2. Subscribe ke `gudang/kimia/suhu` → Hanya terima suhu ✅
3. Subscribe ke `gudang/kimia/kelembaban` → Hanya terima kelembaban ✅

---

## 🔧 Troubleshooting Cepat

| Problem | Solusi Cepat |
|---------|--------------|
| Publisher tidak jalan | Restart simulasi Wokwi |
| Subscriber tidak terima pesan | Cek apakah Publisher sudah jalan |
| Sensor NaN | Tunggu 2-3 detik, restart simulasi |
| Tidak terima Retain Message | Restart Publisher |

Detail lengkap: [TESTING_GUIDE.md](TESTING_GUIDE.md)

---

## 📚 Dokumentasi Lengkap

Untuk penjelasan detail:
- **[README.md](README.md)** - Dokumentasi utama
- **[MQTT_DOCUMENTATION.md](MQTT_DOCUMENTATION.md)** - Penjelasan MQTT, QoS, Wildcard
- **[TESTING_GUIDE.md](TESTING_GUIDE.md)** - Panduan testing lengkap
- **[SUMMARY.md](SUMMARY.md)** - Ringkasan proyek

---

## 📸 Screenshot yang Perlu Dikumpulkan

1. **Wokwi Simulation** - ESP32 + DHT22 berjalan
2. **Serial Monitor** - Log Publisher lengkap
3. **Subscriber Output** - Menampilkan:
   - Wildcard subscription `gudang/kimia/#`
   - Retained Message dengan flag TRUE
   - QoS = 2 untuk semua pesan
   - Format JSON valid

---

## 🎉 Selesai!

Anda telah berhasil:
- ✅ Menjalankan Publisher ESP32 di Wokwi
- ✅ Membaca data dari sensor DHT22
- ✅ Mengirim data dengan MQTT QoS 2
- ✅ Menggunakan Retain Message
- ✅ Testing dengan Wildcard Subscription

**Total waktu: ~5 menit**

---

## 📞 Butuh Bantuan?

- Cek [TESTING_GUIDE.md](TESTING_GUIDE.md) untuk troubleshooting
- Email: support@chemmonitor.com

---

**PT. ChemMonitor** - Sistem Pemantauan Gudang Bahan Kimia  
*Setup Cepat, Monitoring Akurat!*
