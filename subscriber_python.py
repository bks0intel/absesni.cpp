#!/usr/bin/env python3
"""
Subscriber untuk Sistem Pemantauan Gudang Bahan Kimia
PT. ChemMonitor

Deskripsi:
- Subscribe ke topik wildcard gudang/kimia/#
- Menerima data suhu, kelembaban, dan status
- Menampilkan QoS dan Retain flag
- Memproses data JSON

Instalasi:
pip install paho-mqtt

Cara Menjalankan:
python subscriber_python.py
"""

import paho.mqtt.client as mqtt
import json
from datetime import datetime

# Konfigurasi MQTT
BROKER = "broker.emqx.io"
PORT = 1883
TOPIC_WILDCARD = "gudang/kimia/#"
QOS = 2

# Warna untuk terminal (ANSI escape codes)
class Colors:
    HEADER = '\033[95m'
    BLUE = '\033[94m'
    CYAN = '\033[96m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    RED = '\033[91m'
    ENDC = '\033[0m'
    BOLD = '\033[1m'

def print_header():
    """Menampilkan header aplikasi"""
    print("\n" + "="*70)
    print(f"{Colors.BOLD}{Colors.CYAN}Sistem Pemantauan Gudang Bahan Kimia - Subscriber{Colors.ENDC}")
    print(f"{Colors.BOLD}PT. ChemMonitor{Colors.ENDC}")
    print("="*70 + "\n")

def on_connect(client, userdata, flags, rc):
    """Callback saat terhubung ke broker"""
    if rc == 0:
        print(f"{Colors.GREEN}✓ Terhubung ke broker MQTT{Colors.ENDC}")
        print(f"  Broker: {BROKER}")
        print(f"  Port: {PORT}")
        print(f"  QoS: {QOS}\n")
        
        # Subscribe dengan wildcard
        client.subscribe(TOPIC_WILDCARD, qos=QOS)
        print(f"{Colors.GREEN}✓ Berlangganan topik: {TOPIC_WILDCARD}{Colors.ENDC}")
        print(f"{Colors.YELLOW}⏳ Menunggu pesan...{Colors.ENDC}\n")
    else:
        print(f"{Colors.RED}✗ Gagal terhubung, kode: {rc}{Colors.ENDC}")

def format_json(data):
    """Format JSON dengan indentasi"""
    return json.dumps(data, indent=2, ensure_ascii=False)

def process_temperature(data):
    """Proses data suhu"""
    value = data.get('value', 0)
    status = data.get('status', 'UNKNOWN')
    
    status_color = Colors.GREEN if status == "NORMAL" else Colors.RED
    print(f"  🌡️  Suhu: {Colors.BOLD}{value}°C{Colors.ENDC}")
    print(f"  📊 Status: {status_color}{status}{Colors.ENDC}")

def process_humidity(data):
    """Proses data kelembaban"""
    value = data.get('value', 0)
    status = data.get('status', 'UNKNOWN')
    
    status_color = Colors.GREEN if status == "NORMAL" else Colors.RED
    print(f"  💧 Kelembaban: {Colors.BOLD}{value}%{Colors.ENDC}")
    print(f"  📊 Status: {status_color}{status}{Colors.ENDC}")

def process_status(data):
    """Proses data status sistem"""
    device = data.get('device', 'Unknown')
    calibration = data.get('last_calibration', 'Unknown')
    sensor_status = data.get('sensor_status', 'Unknown')
    
    print(f"  🔧 Device: {Colors.BOLD}{device}{Colors.ENDC}")
    print(f"  📅 Kalibrasi Terakhir: {calibration}")
    print(f"  ⚙️  Status Sensor: {sensor_status}")
    print(f"  🌡️  Batas Suhu: {data.get('suhu_min')}°C - {data.get('suhu_max')}°C")
    print(f"  💧 Batas Kelembaban: {data.get('kelembaban_min')}% - {data.get('kelembaban_max')}%")

def on_message(client, userdata, msg):
    """Callback saat menerima pesan"""
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    
    print("\n" + "="*70)
    print(f"{Colors.BOLD}📡 PESAN DITERIMA{Colors.ENDC}")
    print("-"*70)
    print(f"⏰ Waktu: {timestamp}")
    print(f"📍 Topik: {Colors.CYAN}{msg.topic}{Colors.ENDC}")
    print(f"🔒 QoS: {Colors.BOLD}{msg.qos}{Colors.ENDC}")
    
    # Highlight jika retained message
    if msg.retain:
        print(f"📌 Retained: {Colors.YELLOW}{Colors.BOLD}TRUE ⭐{Colors.ENDC}")
    else:
        print(f"📌 Retained: {msg.retain}")
    
    print("-"*70)
    
    # Parse dan tampilkan payload
    try:
        data = json.loads(msg.payload.decode())
        
        # Proses berdasarkan topik
        if "suhu" in msg.topic:
            process_temperature(data)
        elif "kelembaban" in msg.topic:
            process_humidity(data)
        elif "status" in msg.topic:
            process_status(data)
        
        # Tampilkan raw JSON
        print(f"\n{Colors.BLUE}📦 Data JSON:{Colors.ENDC}")
        print(format_json(data))
        
    except json.JSONDecodeError:
        print(f"{Colors.RED}✗ Gagal parse JSON{Colors.ENDC}")
        print(f"Raw Payload: {msg.payload.decode()}")
    except Exception as e:
        print(f"{Colors.RED}✗ Error: {e}{Colors.ENDC}")
    
    print("="*70 + "\n")

def on_disconnect(client, userdata, rc):
    """Callback saat terputus dari broker"""
    if rc != 0:
        print(f"\n{Colors.RED}✗ Terputus dari broker (rc={rc}){Colors.ENDC}")
        print(f"{Colors.YELLOW}⏳ Mencoba reconnect...{Colors.ENDC}\n")

def main():
    """Fungsi utama"""
    print_header()
    
    # Setup MQTT client
    client = mqtt.Client(client_id="Python_Subscriber_ChemMonitor")
    client.on_connect = on_connect
    client.on_message = on_message
    client.on_disconnect = on_disconnect
    
    try:
        print(f"{Colors.YELLOW}🔌 Menghubungkan ke {BROKER}:{PORT}...{Colors.ENDC}")
        client.connect(BROKER, PORT, 60)
        
        # Loop forever
        client.loop_forever()
        
    except KeyboardInterrupt:
        print(f"\n\n{Colors.YELLOW}⏹️  Program dihentikan oleh user{Colors.ENDC}")
        client.disconnect()
        print(f"{Colors.GREEN}✓ Disconnected dari broker{Colors.ENDC}\n")
        
    except Exception as e:
        print(f"\n{Colors.RED}✗ Error: {e}{Colors.ENDC}\n")

if __name__ == "__main__":
    main()
