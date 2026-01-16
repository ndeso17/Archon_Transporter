#ifndef CONTROLLER_PS3_H
#define CONTROLLER_PS3_H

#include <Bluepad32.h>
#include <Arduino.h>

class ControllerPS3 {
public:
    ControllerPS3();
    void begin();
    void update();
    
    // Status
    bool isConnected();
    void clearKeys(); // Hapus bonding lama (Simulasi "Scan Mode")
    
    // Sumbu (Dinormalisasi -255 ke 255)
    int getAxisLX();
    int getAxisLY();
    int getAxisRX();
    int getAxisRY(); // Opsional
    int getAnalogL2(); // Trigger L2 (0-255)
    
    // Tombol
    bool buttonTriangle();
    bool buttonCross();
    bool buttonSquare();
    bool buttonCircle();
    bool buttonL1();
    bool buttonR1();
    bool buttonL2();
    bool buttonR2();
    bool buttonSelect();
    bool buttonStart();
    bool buttonPS();
    
    // D-Pad
    bool dpadUp();
    bool dpadDown();
    bool dpadLeft();
    bool dpadRight();

private:
    ControllerPtr myController;
    static void onConnected(ControllerPtr ctl);
    static void onDisconnected(ControllerPtr ctl);
    static ControllerPS3* instance; // Pembantu untuk callback statis
};

#endif
