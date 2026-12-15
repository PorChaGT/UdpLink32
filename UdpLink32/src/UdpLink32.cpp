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

    State.DPadLeft         = tokenToBool(atoi(tokens[0]));
    State.DPadRight        = tokenToBool(atoi(tokens[1]));
    State.DPadUp           = tokenToBool(atoi(tokens[2]));
    State.DPadDown         = tokenToBool(atoi(tokens[3]));
    State.ButtonSquare     = tokenToBool(atoi(tokens[4]));
    State.ButtonTriangle   = tokenToBool(atoi(tokens[5]));
    State.ButtonCircle     = tokenToBool(atoi(tokens[6]));
    State.ButtonCross      = tokenToBool(atoi(tokens[7]));
    State.ButtonSelect     = tokenToBool(atoi(tokens[8]));
    State.ButtonStart      = tokenToBool(atoi(tokens[9]));
    State.LeftStickX       = tokenToFloat(atoi(tokens[10]));
    State.LeftStickY       = tokenToFloat(atoi(tokens[11]));
    State.RightStickX      = tokenToFloat(atoi(tokens[12]));
    State.RightStickY      = tokenToFloat(atoi(tokens[13]));
    State.LeftShoulder     = tokenToBool(atoi(tokens[14]));
    State.LeftTrigger      = tokenToFloat(atoi(tokens[15]));
    State.LeftStickButton  = tokenToBool(atoi(tokens[16]));
    State.RightShoulder    = tokenToBool(atoi(tokens[17]));
    State.RightTrigger     = tokenToFloat(atoi(tokens[18]));
    State.RightStickButton = tokenToBool(atoi(tokens[19]));
}