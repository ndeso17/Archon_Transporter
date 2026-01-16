#include <Arduino.h>
#include "RobotConfig.h"

#include "ControllerPS3.h"
#include "MecanumDrive.h"
#include "Manipulator.h"
#include "DisplayOLED.h"
#include "BuzzerAlert.h"
#include "DistanceSensor.h"
#include "TactileSensor.h"
#include "EncoderFeedback.h"
#include "IMUSensor.h"

// Set false jika hardware tidak ada
bool ENABLE_DISTANCE_SENSOR = true;
bool ENABLE_TACTILE       = true;
bool ENABLE_ENCODER       = true; 
bool ENABLE_IMU           = true;

// ===================================================================================
// OBJEK GLOBAL
// ===================================================================================
ControllerPS3   controller;
MecanumDrive    driveSystem;
Manipulator     arm;
DisplayOLED     display;
BuzzerAlert     buzzer;

// Sensor (Diinstansiasi tapi digunakan berdasarkan kondisi)
DistanceSensor  distSensor;
TactileSensor   limitSwitch(33, true); // Contoh pin, active low
EncoderFeedback encoders;
IMUSensor       imu;

enum RobotState {
  STATE_BOOT,
  STATE_WAIT_CONTROLLER,
  STATE_READY,
  STATE_MOVE_MANUAL,
  STATE_PICK_HUMAN,
  STATE_TRANSPORT,
  STATE_DROP_HUMAN,
  STATE_REMOVE_RUINS,
  STATE_ERROR
};

RobotState currentState = STATE_BOOT;

void changeState(RobotState newState) {
  currentState = newState;
  
  // Update Layar segera saat perubahan state
  switch(currentState) {
    case STATE_BOOT:            display.showBootLogo(); break;
    case STATE_WAIT_CONTROLLER: display.showPairing(); break;
    case STATE_READY:           display.showReady(); break;
    case STATE_MOVE_MANUAL:     display.showState("MANUAL"); break;
    case STATE_PICK_HUMAN:      display.showState("PICK HUMAN"); break;
    case STATE_TRANSPORT:       display.showState("TRANSPORT"); break;
    case STATE_DROP_HUMAN:      display.showState("DROP HUMAN"); break;
    case STATE_REMOVE_RUINS:    display.showState("REMOVE RUINS"); break;
    case STATE_ERROR:           display.showError("System Error"); break;
  }
}

void handleControlInputs(float speedLimit, bool preciseRotation) {
    // 1. Baca Controller
    int vx = controller.getAxisLX();
    int vy = -controller.getAxisLY(); // Invert Y untuk maju standar
    int w  = controller.getAxisRX();
    
    // 2. Terapkan Asistensi Sensor (Jika Diaktifkan)
    float currentIdx = 1.0;
    
    // Keselamatan: Deteksi Halangan
    if (ENABLE_DISTANCE_SENSOR) {
        if (distSensor.isObstacleNear(15.0) && vy > 0) {
            // Jika bergerak maju dan ada halangan dekat, kurangi kecepatan atau berhenti
            speedLimit *= 0.5;
            buzzer.playWarning(); // Pengecekan kecil, butuh logika loop
        }
    }
    
    // Keselamatan: Deteksi Kemiringan
    if (ENABLE_IMU) {
        if (imu.isTiltDanger()) {
            changeState(STATE_ERROR);
            return;
        }
    }

    // 3. Penggerak
    driveSystem.drive(vx, vy, w, speedLimit);
    
    // 4. Manipulator
    if (controller.buttonTriangle()) arm.liftUp();
    else if (controller.buttonCross()) arm.liftDown();
    else arm.stopLift();
    
    if (controller.buttonSquare()) arm.closeGripper();
    if (controller.buttonCircle()) arm.openGripper();
    
    // Berhenti saat disentuh untuk Gripper (Opsi Auto-Stop)
    /*
    if (ENABLE_TACTILE && limitSwitch.isPressed()) {
        // Contoh: Berhenti menutup jika objek terdeteksi
    }
    */
}

void setup() {
    Serial.begin(115200);
    
    // Init Inti
    display.begin();
    display.showBootLogo();
    delay(1000);
    
    controller.begin();
    driveSystem.begin();
    arm.begin();
    buzzer.begin();
    buzzer.playBoot();
    
    // Init Sensor Asisten
    if (ENABLE_DISTANCE_SENSOR) distSensor.begin();
    if (ENABLE_TACTILE) limitSwitch.begin();
    if (ENABLE_ENCODER) encoders.begin();
    if (ENABLE_IMU) imu.begin();
    
    changeState(STATE_BOOT);
}

void loop() {
    // 1. Update Modul Inti
    controller.update(); // Update Bluepad32
    buzzer.update();
    
    // 2. Failsafe: Cek Koneksi Controller
    // Jika tidak terhubung, paksa ke WAIT_CONTROLLER kecuali sedang BOOT
    if (currentState != STATE_BOOT && currentState != STATE_WAIT_CONTROLLER) {
        if (!controller.isConnected()) {
            driveSystem.stop();
            arm.stopLift();
            buzzer.playDisconnected();
            changeState(STATE_WAIT_CONTROLLER);
            return;
        }
    }
    
    // 3. Logika State Machine
    switch (currentState) {
        case STATE_BOOT:
            if (millis() > 2000) changeState(STATE_WAIT_CONTROLLER);
            break;
            
        case STATE_WAIT_CONTROLLER:
            if (controller.isConnected()) {
                buzzer.playConnected();
                changeState(STATE_READY);
            }
            break;
            
        case STATE_READY:
            // Pemilihan Mode
            if (controller.buttonR1()) changeState(STATE_MOVE_MANUAL);
            if (controller.buttonL1()) changeState(STATE_PICK_HUMAN);
            break;
            
        case STATE_MOVE_MANUAL:
            handleControlInputs(1.0, false);
            if (controller.buttonL2()) changeState(STATE_TRANSPORT);
            if (controller.buttonSelect()) changeState(STATE_READY);
            break;
            
        case STATE_PICK_HUMAN:
            handleControlInputs(0.4, true); // Mode Presisi
            if (controller.buttonR1()) changeState(STATE_TRANSPORT);
            if (controller.buttonSelect()) changeState(STATE_READY);
            break;
            
        case STATE_TRANSPORT:
            handleControlInputs(0.6, true); // Mode Stabil
            if (controller.buttonL1()) changeState(STATE_DROP_HUMAN);
            break;
            
        case STATE_DROP_HUMAN:
             handleControlInputs(0.3, true); // Lambat
             if (controller.buttonSelect()) changeState(STATE_READY);
             break;
             
        case STATE_REMOVE_RUINS:
             handleControlInputs(0.8, false);
             if (controller.buttonSelect()) changeState(STATE_READY);
             break;
             
        case STATE_ERROR:
             driveSystem.stop();
             arm.stopLift();
             if (controller.buttonSelect()) changeState(STATE_READY); // Reset
             break;
    }
}
