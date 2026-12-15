#include <UdpLink32.h>

UdpLink32 udpLink;

void setup() {
    Serial.begin(115200);
    udpLink.begin("UdpLink32 Test", nullptr, true);
}

void loop() {
    udpLink.update();

    if (udpLink.isConnected) {
        Serial.print("DPadLeft: "); Serial.print(udpLink.State.DPadLeft);
        Serial.print(", DPadRight: "); Serial.print(udpLink.State.DPadRight);
        Serial.print(", DPadUp: "); Serial.print(udpLink.State.DPadUp);
        Serial.print(", DPadDown: "); Serial.print(udpLink.State.DPadDown);

        Serial.println("ButtonSquare: "); Serial.print(udpLink.State.ButtonSquare);
        Serial.print(", ButtonTriangle: "); Serial.print(udpLink.State.ButtonTriangle);
        Serial.print(", ButtonCircle: "); Serial.print(udpLink.State.ButtonCircle);
        Serial.print(", ButtonCross: "); Serial.print(udpLink.State.ButtonCross);

        Serial.println("ButtonSelect: "); Serial.print(udpLink.State.ButtonSelect);
        Serial.print(", ButtonStart: "); Serial.print(udpLink.State.ButtonStart);

        Serial.println("LeftStickX: "); Serial.print(udpLink.State.LeftStickX);
        Serial.print(", LeftStickY: "); Serial.print(udpLink.State.LeftStickY);

        Serial.println("RightStickX: "); Serial.print(udpLink.State.RightStickX);
        Serial.print(", RightStickY: "); Serial.print(udpLink.State.RightStickY);

        Serial.println("LeftShoulder: "); Serial.print(udpLink.State.LeftShoulder);
        Serial.print(", LeftTrigger: "); Serial.print(udpLink.State.LeftTrigger);
        Serial.print(", LeftStickButton: "); Serial.print(udpLink.State.LeftStickButton);

        Serial.println("RightShoulder: "); Serial.print(udpLink.State.RightShoulder);
        Serial.print(", RightTrigger: "); Serial.print(udpLink.State.RightTrigger);
        Serial.print(", RightStickButton: "); Serial.print(udpLink.State.RightStickButton);
        delay(100); // Adjust the delay as needed
    }
}