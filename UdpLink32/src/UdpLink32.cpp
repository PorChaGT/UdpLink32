#include "UdpLink32.h"
#include <string.h>
#include <stdlib.h>

UdpLink32::UdpLink32(uint16_t port, uint32_t disconnectMs) : _port(port), disconnectMs(disconnectMs) {}

void UdpLink32::begin(const char* SSID, const char* password, bool verbose) {
    bool apOnline = false;
    if (password != nullptr && strlen(password) >= 8) {
        WiFi.softAP(SSID, password);
        if (verbose) {
            Serial.println("Started WiFi with Password");
        }
    } else {
        WiFi.softAP(SSID, nullptr);
        if (verbose) {
            Serial.println("Started WiFi without Password, set a password longer than 8 characters");
        }
    }
    _udp.begin(_port);
}

void UdpLink32::update() {
    int packetSize = _udp.parsePacket();
    if (packetSize) {
        int len = _udp.read(_buffer, sizeof(_buffer) - 1);
        if (len > 0) {
            _buffer[len] = '\0';
            parsePacket(_buffer);
            isConnected = true;
            _lastPacketTime = millis();
        }
    }
    
    if (isConnected && (millis() - _lastPacketTime > disconnectMs)) {
        isConnected = false;
    }
}
