# Dokumentasi MQTT - Sistem Pemantauan Gudang Bahan Kimia

## 📋 Ringkasan Implementasi

Sistem ini menggunakan protokol MQTT untuk mengirimkan data sensor dari gudang bahan kimia ke sistem notifikasi dengan menggunakan:
- **QoS Level 2** (Exactly Once) untuk semua pesan
- **Retain Message** untuk status kalibrasi sensor
- **Wildcard Subscription** untuk menerima semua data gudang

---

## 🔌 Konfigurasi Broker MQTT

- **Broker**: broker.emqx.io (EMQX Public Broker)
- **Port**: 1883
- **Protocol**: MQTT v3.1.1
- **Client ID Publisher**: ESP32_ChemMonitor_Publisher

---

## 📡 Topik MQTT Publisher

### 1. Topik Data Suhu
```
Topik: gudang/kimia/suhu
QoS: 2 (Exactly Once)
Retained: false
Interval: 5 detik
```

**Format Pesan (JSON):**
```json
{
  "value": 22.5,
  "unit": "celsius",
  "status": "NORMAL",
  "timestamp": 12345678
}
```

**Status:**
- `NORMAL`: Suhu dalam rentang 15-25°C
- `CRITICAL`: Suhu di luar rentang aman

---

### 2. Topik Data Kelembaban
```
Topik: gudang/kimia/kelembaban
QoS: 2 (Exactly Once)
Retained: false
Interval: 5 detik
```

**Format Pesan (JSON):**
```json
{
  "value": 55.0,
  "unit": "percent",
  "status": "NORMAL",
  "timestamp": 12345678
}
```

**Status:**
- `NORMAL`: Kelembaban dalam rentang 40-60%
- `CRITICAL`: Kelembaban di luar rentang aman

---

### 3. Topik Status Sistem (RETAIN MESSAGE)
```
Topik: gudang/kimia/status
QoS: 2 (Exactly Once)
Retained: true ⭐
Dikirim: Saat koneksi pertama kali
```

**Format Pesan (JSON):**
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

**Tujuan Retain Message:**
- Subscriber baru langsung menerima informasi status terkini
- Tidak perlu menunggu Publisher mengirim ulang
- Menyimpan konfigurasi ambang batas kritis
- Menampilkan tanggal kalibrasi terakhir

---

## 🎯 Topik Wildcard untuk Subscriber

### Wildcard Pattern
```
gudang/kimia/#
```

**Penjelasan:**
- `#` adalah multi-level wildcard yang mencakup semua subtopik
- Subscriber dengan topik `gudang/kimia/#` akan menerima pesan dari:
  - ✅ `gudang/kimia/suhu`
  - ✅ `gudang/kimia/kelembaban`
  - ✅ `gudang/kimia/status`
  - ✅ Semua topik lain yang dimulai dengan `gudang/kimia/`

**Keuntungan:**
- Tidak perlu subscribe ke setiap topik secara terpisah
- Mudah menambahkan sensor baru tanpa mengubah subscriber
- Satu koneksi untuk semua data gudang

---

## 🔒 Quality of Service (QoS) Level 2

### Mengapa QoS 2?

**QoS 2 (Exactly Once)** dipilih karena:

1. **Data Kritis**: Suhu dan kelembaban bahan kimia adalah data kritis yang tidak boleh hilang atau duplikat
2. **Keamanan**: Duplikasi data bisa menyebabkan false alarm
3. **Akurasi**: Setiap pembacaan sensor harus sampai tepat satu kali
4. **Compliance**: Memenuhi standar keamanan gudang bahan kimia

### Alur QoS 2
```
Publisher                    Broker                    Subscriber
    |                          |                          |
    |------- PUBLISH --------->|                          |
    |<------ PUBREC ----------|                          |
    |------- PUBREL --------->|                          |
    |<------ PUBCOMP ---------|                          |
    |                          |------- PUBLISH --------->|
    |                          |<------ PUBREC ----------|
    |                          |------- PUBREL --------->|
    |                          |<------ PUBCOMP ---------|
```

**Karakteristik:**
- ✅ Pesan dijamin sampai tepat satu kali
- ✅ Tidak ada duplikasi
- ✅ Tidak ada kehilangan data
- ⚠️ Overhead lebih besar (4-way handshake)
- ⚠️ Latency lebih tinggi

---

## 📊 Perbandingan QoS Levels

| Aspek | QoS 0 | QoS 1 | QoS 2 ✅ |
|-------|-------|-------|---------|
| Jaminan Pengiriman | Tidak ada | Minimal 1x | Tepat 1x |
| Duplikasi | Mungkin hilang | Mungkin duplikat | Tidak ada |
| Handshake | Tidak ada | 2-way | 4-way |
| Overhead | Rendah | Sedang | Tinggi |
| Use Case | Sensor non-kritis | Logging | Data kritis ⭐ |

---

## 🧪 Cara Testing Subscriber

### Menggunakan MQTT Explorer (Recommended)

1. **Download MQTT Explorer**: http://mqtt-explorer.com/
2. **Koneksi ke Broker**:
   - Host: `broker.emqx.io`
   - Port: `1883`
   - Protocol: `mqtt://`
3. **Subscribe ke Wildcard**:
   - Topik: `gudang/kimia/#`
4. **Verifikasi**:
   - ✅ Terima pesan dari `gudang/kimia/status` (Retained) segera setelah subscribe
   - ✅ Terima pesan dari `gudang/kimia/suhu` setiap 5 detik
   - ✅ Terima pesan dari `gudang/kimia/kelembaban` setiap 5 detik
   - ✅ QoS ditampilkan sebagai "2"

---

### Menggunakan Mosquitto Client (Command Line)

```bash
# Subscribe dengan wildcard dan QoS 2
mosquitto_sub -h broker.emqx.io -t "gudang/kimia/#" -q 2 -v

# Output yang diharapkan:
# gudang/kimia/status {"device":"ESP32_ChemMonitor",...}  (Langsung muncul - Retained)
# gudang/kimia/suhu {"value":22.5,...}
# gudang/kimia/kelembaban {"value":55.0,...}
```

**Parameter:**
- `-h`: Host broker
- `-t`: Topik (dengan wildcard)
- `-q`: QoS level
- `-v`: Verbose (tampilkan topik)

---

### Menggunakan Python (paho-mqtt)

```python
import paho.mqtt.client as mqtt

def on_connect(client, userdata, flags, rc):
    print(f"Connected with result code {rc}")
    # Subscribe dengan wildcard dan QoS 2
    client.subscribe("gudang/kimia/#", qos=2)
    print("Subscribed to: gudang/kimia/#")

def on_message(client, userdata, msg):
    print(f"\n{'='*50}")
    print(f"Topik: {msg.topic}")
    print(f"QoS: {msg.qos}")
    print(f"Retained: {msg.retain}")
    print(f"Payload: {msg.payload.decode()}")
    print(f"{'='*50}\n")

# Setup client
client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

# Connect ke broker
client.connect("broker.emqx.io", 1883, 60)

# Loop
client.loop_forever()
```

---

### Menggunakan Node.js (mqtt.js)

```javascript
const mqtt = require('mqtt');

const client = mqtt.connect('mqtt://broker.emqx.io:1883');

client.on('connect', () => {
    console.log('Connected to MQTT Broker');
    
    // Subscribe dengan wildcard dan QoS 2
    client.subscribe('gudang/kimia/#', { qos: 2 }, (err) => {
        if (!err) {
            console.log('Subscribed to: gudang/kimia/#');
        }
    });
});

client.on('message', (topic, message, packet) => {
    console.log('\n' + '='.repeat(50));
    console.log(`Topik: ${topic}`);
    console.log(`QoS: ${packet.qos}`);
    console.log(`Retained: ${packet.retain}`);
    console.log(`Payload: ${message.toString()}`);
    console.log('='.repeat(50) + '\n');
});
```

---

## ✅ Checklist Verifikasi

### Publisher (ESP32)
- [ ] ESP32 terhubung ke WiFi
- [ ] Koneksi ke broker MQTT berhasil
- [ ] Sensor DHT22 membaca data dengan benar
- [ ] Pesan suhu dikirim setiap 5 detik dengan QoS 2
- [ ] Pesan kelembaban dikirim setiap 5 detik dengan QoS 2
- [ ] Pesan status dikirim dengan Retain flag saat koneksi pertama
- [ ] Serial Monitor menampilkan log pengiriman

### Subscriber
- [ ] Koneksi ke broker berhasil
- [ ] Subscribe menggunakan wildcard `gudang/kimia/#`
- [ ] Menerima pesan status (Retained) segera setelah subscribe
- [ ] Menerima pesan suhu setiap 5 detik
- [ ] Menerima pesan kelembaban setiap 5 detik
- [ ] QoS ditampilkan sebagai "2" untuk semua pesan
- [ ] Format JSON valid dan dapat di-parse

---

## 🔍 Troubleshooting

### Publisher tidak terhubung ke broker
- Cek koneksi internet di Wokwi
- Pastikan broker `broker.emqx.io` tidak down
- Coba broker alternatif: `test.mosquitto.org`

### Subscriber tidak menerima Retain Message
- Pastikan Publisher sudah mengirim pesan status minimal sekali
- Cek apakah Retain flag diset ke `true` di Publisher
- Gunakan MQTT Explorer untuk verifikasi pesan retained di broker

### QoS tidak sesuai
- Pastikan buffer size cukup besar: `client.setBufferSize(512)`
- Verifikasi parameter `qos` saat publish
- Cek log Serial Monitor untuk konfirmasi

### Data sensor tidak valid (NaN)
- Cek koneksi DHT22 ke ESP32
- Pastikan pin DHT22 terhubung ke GPIO 15
- Tunggu beberapa detik untuk sensor warming up

---

## 📚 Referensi

- [MQTT Protocol Specification](http://docs.oasis-open.org/mqtt/mqtt/v3.1.1/mqtt-v3.1.1.html)
- [EMQX Public Broker](https://www.emqx.com/en/mqtt/public-mqtt5-broker)
- [PubSubClient Library](https://pubsubclient.knolleary.net/)
- [DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)
- [Wokwi ESP32 Simulator](https://docs.wokwi.com/parts/wokwi-esp32-devkit-v1)

---

## 📞 Support

Untuk pertanyaan atau masalah, hubungi:
- **Email**: support@chemmonitor.com
- **Tim IoT**: iot-team@chemmonitor.com

---

**PT. ChemMonitor** - Sistem Pemantauan Gudang Bahan Kimia
