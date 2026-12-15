#ifndef UdpLink32_h
#define UdpLink32_h

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

struct ControllerState {
    bool DPadLeft = false, DPadRight = false, DPadUp = false, DPadDown = false;
    bool ButtonSquare = false, ButtonTriangle = false, ButtonCircle = false, ButtonCross = false;
    bool ButtonSelect = false, ButtonStart = false;
    float LeftStickX = 0.0f, LeftStickY = 0.0f;
    float RightStickX = 0.0f, RightStickY = 0.0f;
    bool LeftShoulder = false;
    float LeftTrigger = 0.0f;
    bool LeftStickButton = false;
    bool RightShoulder = false;
    float RightTrigger = 0.0f;
    bool RightStickButton = false;
};

class UdpLink32 {
public:
    UdpLink32(uint16_t port = 4210, uint32_t disconnectMs = 500);
    void begin(const char* SSID, const char* password, bool verbose = false);
    void update();
    uint32_t disconnectMs = 500;
    bool isConnected = false;
    ControllerState State;

private:
    WiFiUDP _udp;
    uint16_t _port = 4210;
    char _buffer[160];
    unsigned long _lastPacketTime = 0;
    void parsePacket(char* packet);
    bool tokenToBool(int token);
    float tokenToFloat(int token);
};

#endif