#include "ControllerPS3.h"

ControllerPS3* ControllerPS3::instance = nullptr;

ControllerPS3::ControllerPS3() {
    myController = nullptr;
    instance = this;
}

void ControllerPS3::onConnected(ControllerPtr ctl) {
    if (instance && instance->myController == nullptr) {
        Serial.println("CALLBACK: Controller Connected");
        instance->myController = ctl;
    }
}

void ControllerPS3::onDisconnected(ControllerPtr ctl) {
    if (instance && instance->myController == ctl) {
        Serial.println("CALLBACK: Controller Disconnected");
        instance->myController = nullptr;
    }
}

void ControllerPS3::begin() {
    String fv = BP32.firmwareVersion();
    Serial.print("Bluepad32 Firmware: ");
    Serial.println(fv);
    
    // Setup callback
    BP32.setup(&ControllerPS3::onConnected, &ControllerPS3::onDisconnected);
}

void ControllerPS3::clearKeys() {
    BP32.forgetBluetoothKeys();
    Serial.println("Bluetooth Keys Cleared! (Ready for New Pairing)");
}

void ControllerPS3::update() {
    BP32.update();
}

bool ControllerPS3::isConnected() {
    return (myController != nullptr && myController->isConnected());
}

int ControllerPS3::getAxisLX() {
    if (!isConnected()) return 0;
    int val = myController->axisX();
    if (abs(val) < 20) return 0; // Zona mati (Deadzone)
    return map(val, -512, 512, -255, 255);
}

int ControllerPS3::getAxisLY() {
    if (!isConnected()) return 0;
    int val = myController->axisY();
    if (abs(val) < 20) return 0;
    return map(val, -512, 512, -255, 255); // CATATAN: Y mungkin butuh inversi tergantung preferensi user, biarkan map mentah disini
}

int ControllerPS3::getAxisRX() {
    if (!isConnected()) return 0;
    int val = myController->axisRX();
    if (abs(val) < 20) return 0;
    return map(val, -512, 512, -255, 255);
}

int ControllerPS3::getAxisRY() {
    if (!isConnected()) return 0;
    int val = myController->axisRY();
    if (abs(val) < 20) return 0;
    return map(val, -512, 512, -255, 255);
}

int ControllerPS3::getAnalogL2() {
    if (!isConnected()) return 0;
    return myController->brake(); // Nilai 0 - 255
}

bool ControllerPS3::buttonTriangle() { return isConnected() && myController->y(); }
bool ControllerPS3::buttonCross() { return isConnected() && myController->a(); }
bool ControllerPS3::buttonSquare() { return isConnected() && myController->x(); }
bool ControllerPS3::buttonCircle() { return isConnected() && myController->b(); }

bool ControllerPS3::buttonL1() { return isConnected() && myController->l1(); }
bool ControllerPS3::buttonR1() { return isConnected() && myController->r1(); }
bool ControllerPS3::buttonL2() { return isConnected() && myController->l2(); }
bool ControllerPS3::buttonR2() { return isConnected() && myController->r2(); }

bool ControllerPS3::buttonSelect() { return isConnected() && (myController->miscButtons() & 0x01); }
bool ControllerPS3::buttonStart() { return isConnected() && (myController->miscButtons() & 0x02); }
bool ControllerPS3::buttonPS() { return isConnected() && (myController->miscButtons() & 0x04); }

bool ControllerPS3::dpadUp() { return isConnected() && (myController->dpad() & 0x01); }
bool ControllerPS3::dpadDown() { return isConnected() && (myController->dpad() & 0x02); }
bool ControllerPS3::dpadRight() { return isConnected() && (myController->dpad() & 0x04); }
bool ControllerPS3::dpadLeft() { return isConnected() && (myController->dpad() & 0x08); }
