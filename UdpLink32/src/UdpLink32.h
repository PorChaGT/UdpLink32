#ifndef UdpLink32_h
#define UdpLink32_h

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

    struct ControllerState {
        bool DPadLeft = false, DPadRight = false, DPadUp = false, DPadDown = false;
        bool ButtonSquare = false, ButtonTriangle = false, ButtonCircle = false, ButtonCross = false;
        bool ButtonSelect = false, ButtonStart = false;
        int LeftStickX = 0, LeftStickY = 0;
        int RightStickX = 0, RightStickY = 0;
        bool LeftShoulder = false;
        int LeftTrigger = 0;
        bool LeftStickButton = false;
        bool RightShoulder = false;
        int RightTrigger = 0;
        bool RightStickButton = false;
    };


class UdpLink32 {
public:
    UdpLink32();
    void begin(const char* SSID, const char* password);
    void update();
    int disconnectMs = 500;
    bool isConnected = false;
    ControllerState state;

private:
    WiFiUDP _udp;
    uint16_t _port = 4210;
    char _buffer[160];
    unsigned long _lastPacketTime = 0;
    void parsePacket(const char* packet);

};

#endif