#!/usr/bin/env node
/**
 * Subscriber untuk Sistem Pemantauan Gudang Bahan Kimia
 * PT. ChemMonitor
 * 
 * Deskripsi:
 * - Subscribe ke topik wildcard gudang/kimia/#
 * - Menerima data suhu, kelembaban, dan status
 * - Menampilkan QoS dan Retain flag
 * - Memproses data JSON
 * 
 * Instalasi:
 * npm install mqtt
 * 
 * Cara Menjalankan:
 * node subscriber_nodejs.js
 */

const mqtt = require('mqtt');

// Konfigurasi MQTT
const BROKER = 'mqtt://broker.emqx.io:1883';
const TOPIC_WILDCARD = 'gudang/kimia/#';
const QOS = 2;

// Warna untuk terminal (ANSI escape codes)
const colors = {
    reset: '\x1b[0m',
    bright: '\x1b[1m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    yellow: '\x1b[33m',
    red: '\x1b[31m',
    blue: '\x1b[34m',
    magenta: '\x1b[35m'
};

/**
 * Menampilkan header aplikasi
 */
function printHeader() {
    console.log('\n' + '='.repeat(70));
    console.log(`${colors.bright}${colors.cyan}Sistem Pemantauan Gudang Bahan Kimia - Subscriber${colors.reset}`);
    console.log(`${colors.bright}PT. ChemMonitor${colors.reset}`);
    console.log('='.repeat(70) + '\n');
}

/**
 * Format timestamp
 */
function getTimestamp() {
    const now = new Date();
    return now.toLocaleString('id-ID', {
        year: 'numeric',
        month: '2-digit',
        day: '2-digit',
        hour: '2-digit',
        minute: '2-digit',
        second: '2-digit'
    });
}

/**
 * Proses data suhu
 */
function processTemperature(data) {
    const value = data.value || 0;
    const status = data.status || 'UNKNOWN';
    const statusColor = status === 'NORMAL' ? colors.green : colors.red;
    
    console.log(`  🌡️  Suhu: ${colors.bright}${value}°C${colors.reset}`);
    console.log(`  📊 Status: ${statusColor}${status}${colors.reset}`);
}

/**
 * Proses data kelembaban
 */
function processHumidity(data) {
    const value = data.value || 0;
    const status = data.status || 'UNKNOWN';
    const statusColor = status === 'NORMAL' ? colors.green : colors.red;
    
    console.log(`  💧 Kelembaban: ${colors.bright}${value}%${colors.reset}`);
    console.log(`  📊 Status: ${statusColor}${status}${colors.reset}`);
}

/**
 * Proses data status sistem
 */
function processStatus(data) {
    console.log(`  🔧 Device: ${colors.bright}${data.device || 'Unknown'}${colors.reset}`);
    console.log(`  📅 Kalibrasi Terakhir: ${data.last_calibration || 'Unknown'}`);
    console.log(`  ⚙️  Status Sensor: ${data.sensor_status || 'Unknown'}`);
    console.log(`  🌡️  Batas Suhu: ${data.suhu_min}°C - ${data.suhu_max}°C`);
    console.log(`  💧 Batas Kelembaban: ${data.kelembaban_min}% - ${data.kelembaban_max}%`);
}

/**
 * Main function
 */
function main() {
    printHeader();
    
    console.log(`${colors.yellow}🔌 Menghubungkan ke ${BROKER}...${colors.reset}`);
    
    // Connect ke MQTT broker
    const client = mqtt.connect(BROKER, {
        clientId: 'NodeJS_Subscriber_ChemMonitor',
        clean: true,
        connectTimeout: 4000,
        reconnectPeriod: 1000
    });
    
    // Event: Connected
    client.on('connect', () => {
        console.log(`${colors.green}✓ Terhubung ke broker MQTT${colors.reset}`);
        console.log(`  Broker: ${BROKER}`);
        console.log(`  QoS: ${QOS}\n`);
        
        // Subscribe dengan wildcard
        client.subscribe(TOPIC_WILDCARD, { qos: QOS }, (err) => {
            if (!err) {
                console.log(`${colors.green}✓ Berlangganan topik: ${TOPIC_WILDCARD}${colors.reset}`);
                console.log(`${colors.yellow}⏳ Menunggu pesan...${colors.reset}\n`);
            } else {
                console.log(`${colors.red}✗ Gagal subscribe: ${err.message}${colors.reset}`);
            }
        });
    });
    
    // Event: Message received
    client.on('message', (topic, message, packet) => {
        const timestamp = getTimestamp();
        
        console.log('\n' + '='.repeat(70));
        console.log(`${colors.bright}📡 PESAN DITERIMA${colors.reset}`);
        console.log('-'.repeat(70));
        console.log(`⏰ Waktu: ${timestamp}`);
        console.log(`📍 Topik: ${colors.cyan}${topic}${colors.reset}`);
        console.log(`🔒 QoS: ${colors.bright}${packet.qos}${colors.reset}`);
        
        // Highlight jika retained message
        if (packet.retain) {
            console.log(`📌 Retained: ${colors.yellow}${colors.bright}TRUE ⭐${colors.reset}`);
        } else {
            console.log(`📌 Retained: ${packet.retain}`);
        }
        
        console.log('-'.repeat(70));
        
        // Parse dan tampilkan payload
        try {
            const data = JSON.parse(message.toString());
            
            // Proses berdasarkan topik
            if (topic.includes('suhu')) {
                processTemperature(data);
            } else if (topic.includes('kelembaban')) {
                processHumidity(data);
            } else if (topic.includes('status')) {
                processStatus(data);
            }
            
            // Tampilkan raw JSON
            console.log(`\n${colors.blue}📦 Data JSON:${colors.reset}`);
            console.log(JSON.stringify(data, null, 2));
            
        } catch (err) {
            console.log(`${colors.red}✗ Gagal parse JSON${colors.reset}`);
            console.log(`Raw Payload: ${message.toString()}`);
        }
        
        console.log('='.repeat(70) + '\n');
    });
    
    // Event: Error
    client.on('error', (err) => {
        console.log(`${colors.red}✗ Error: ${err.message}${colors.reset}`);
    });
    
    // Event: Disconnect
    client.on('disconnect', () => {
        console.log(`${colors.yellow}⚠️  Terputus dari broker${colors.reset}`);
    });
    
    // Event: Reconnect
    client.on('reconnect', () => {
        console.log(`${colors.yellow}🔄 Mencoba reconnect...${colors.reset}`);
    });
    
    // Handle Ctrl+C
    process.on('SIGINT', () => {
        console.log(`\n\n${colors.yellow}⏹️  Program dihentikan oleh user${colors.reset}`);
        client.end();
        console.log(`${colors.green}✓ Disconnected dari broker${colors.reset}\n`);
        process.exit(0);
    });
}

// Run main function
main();
