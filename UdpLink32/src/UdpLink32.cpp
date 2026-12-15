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
float UdpLink32::tokenToFloat(int token) {
    return (static_cast<float>(token) - 100.0f) / 100.0f;
}

bool UdpLink32::tokenToBool(int token) {
    return token == 1;
}

void UdpLink32::parsePacket(char* packet) {
    // Format: DPadLeft,DPadRight,DPadUp,DPadDown,ButtonSquare,ButtonTriangle,ButtonCircle,ButtonCross,ButtonSelect,ButtonStart,LeftStickX,LeftStickY,RightStickX,RightStickY,LeftShoulder,LeftTrigger,LeftStickButton,RightShoulder,RightTrigger,RightStickButton
    char* tokens[20] = {nullptr};
    int tokenCount = 0;

    char* tok = strtok(packet, ",");
    while (tok != nullptr && tokenCount < 20) {
        tokens[tokenCount++] = tok;
        tok = strtok(nullptr, ",");
    }

    if (tokenCount < 20) {
        return;
    }

    state.DPadLeft         = tokenToBool(atoi(tokens[0]));
    state.DPadRight        = tokenToBool(atoi(tokens[1]));
    state.DPadUp           = tokenToBool(atoi(tokens[2]));
    state.DPadDown         = tokenToBool(atoi(tokens[3]));
    state.ButtonSquare     = tokenToBool(atoi(tokens[4]));
    state.ButtonTriangle   = tokenToBool(atoi(tokens[5]));
    state.ButtonCircle     = tokenToBool(atoi(tokens[6]));
    state.ButtonCross      = tokenToBool(atoi(tokens[7]));
    state.ButtonSelect     = tokenToBool(atoi(tokens[8]));
    state.ButtonStart      = tokenToBool(atoi(tokens[9]));
    state.LeftStickX       = tokenToFloat(atoi(tokens[10]));
    state.LeftStickY       = tokenToFloat(atoi(tokens[11]));
    state.RightStickX      = tokenToFloat(atoi(tokens[12]));
    state.RightStickY      = tokenToFloat(atoi(tokens[13]));
    state.LeftShoulder     = tokenToBool(atoi(tokens[14]));
    state.LeftTrigger      = tokenToFloat(atoi(tokens[15]));
    state.LeftStickButton  = tokenToBool(atoi(tokens[16]));
    state.RightShoulder    = tokenToBool(atoi(tokens[17]));
    state.RightTrigger     = tokenToFloat(atoi(tokens[18]));
    state.RightStickButton = tokenToBool(atoi(tokens[19]));
}