#!/bin/bash

###############################################################################
# Subscriber untuk Sistem Pemantauan Gudang Bahan Kimia
# PT. ChemMonitor
#
# Deskripsi:
# - Subscribe ke topik wildcard gudang/kimia/# menggunakan mosquitto_sub
# - Menampilkan semua pesan dengan topik dan QoS
#
# Instalasi (Ubuntu/Debian):
# sudo apt-get install mosquitto-clients
#
# Instalasi (macOS):
# brew install mosquitto
#
# Cara Menjalankan:
# chmod +x subscriber_mosquitto.sh
# ./subscriber_mosquitto.sh
###############################################################################

# Warna untuk terminal
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
BOLD='\033[1m'
NC='\033[0m' # No Color

# Konfigurasi MQTT
BROKER="broker.emqx.io"
PORT=1883
TOPIC="gudang/kimia/#"
QOS=2

# Fungsi untuk menampilkan header
print_header() {
    echo ""
    echo "======================================================================"
    echo -e "${BOLD}${CYAN}Sistem Pemantauan Gudang Bahan Kimia - Subscriber${NC}"
    echo -e "${BOLD}PT. ChemMonitor${NC}"
    echo "======================================================================"
    echo ""
}

# Fungsi untuk cek apakah mosquitto_sub terinstall
check_mosquitto() {
    if ! command -v mosquitto_sub &> /dev/null; then
        echo -e "${RED}✗ mosquitto_sub tidak ditemukan!${NC}"
        echo ""
        echo "Instalasi:"
        echo "  Ubuntu/Debian: sudo apt-get install mosquitto-clients"
        echo "  macOS:         brew install mosquitto"
        echo "  Fedora/RHEL:   sudo dnf install mosquitto"
        echo ""
        exit 1
    fi
}

# Fungsi untuk menampilkan info koneksi
print_connection_info() {
    echo -e "${GREEN}✓ mosquitto_sub ditemukan${NC}"
    echo ""
    echo "Konfigurasi:"
    echo "  Broker: $BROKER"
    echo "  Port:   $PORT"
    echo "  Topik:  $TOPIC"
    echo "  QoS:    $QOS"
    echo ""
    echo -e "${GREEN}✓ Berlangganan topik: $TOPIC${NC}"
    echo -e "${YELLOW}⏳ Menunggu pesan... (Tekan Ctrl+C untuk berhenti)${NC}"
    echo ""
    echo "======================================================================"
    echo ""
}

# Fungsi untuk handle Ctrl+C
cleanup() {
    echo ""
    echo ""
    echo -e "${YELLOW}⏹️  Program dihentikan oleh user${NC}"
    echo -e "${GREEN}✓ Disconnected dari broker${NC}"
    echo ""
    exit 0
}

# Main function
main() {
    # Tampilkan header
    print_header
    
    # Cek mosquitto_sub
    check_mosquitto
    
    # Tampilkan info koneksi
    print_connection_info
    
    # Set trap untuk Ctrl+C
    trap cleanup SIGINT
    
    # Subscribe dengan mosquitto_sub
    # -h: host broker
    # -p: port
    # -t: topik (dengan wildcard)
    # -q: QoS level
    # -v: verbose (tampilkan topik)
    # -F: format output
    mosquitto_sub \
        -h "$BROKER" \
        -p "$PORT" \
        -t "$TOPIC" \
        -q "$QOS" \
        -v \
        -F "
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
📡 PESAN DITERIMA
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
⏰ Waktu:    %I:%M:%S %p
📍 Topik:    %t
🔒 QoS:      %q
📦 Payload:  %p
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
"
}

# Run main function
main
