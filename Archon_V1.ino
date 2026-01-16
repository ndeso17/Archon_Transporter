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
bool ENABLE_DISTANCE_SENSOR = false;
bool ENABLE_TACTILE       = false;
bool ENABLE_ENCODER       = true; 
bool ENABLE_IMU           = false;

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
TactileSensor   limitSwitch(36, true);
EncoderFeedback encoders;
IMUSensor       imu;

enum RobotState {
  STATE_BOOT,
  STATE_WAIT_CONTROLLER,
  STATE_READY,
  STATE_MANUAL,
  STATE_AUTO_MODE,
  STATE_ERROR
};

RobotState currentState = STATE_BOOT;

void changeState(RobotState newState) {
  currentState = newState;
  
  // Update Layar segera saat perubahan state
  switch(currentState) {
    case STATE_BOOT:            display.showBootLogo(); break;
    case STATE_WAIT_CONTROLLER: 
        Serial.println("State: Menunggu Controller PS3..."); 
        display.showPairing(); 
        break;
    case STATE_READY:           Serial.println("State: READY"); display.showReady(); break;
    case STATE_MANUAL:          Serial.println("State: MANUAL"); display.showState("MANUAL"); break;
    case STATE_AUTO_MODE:       Serial.println("State: AUTO MODE"); display.showState("AUTO MODE"); break;
    case STATE_ERROR:           Serial.println("State: ERROR"); display.showError("System Error"); break;
  }
}

bool checkAllSensorsReady() {
    bool ready = true;
    if (!ENABLE_DISTANCE_SENSOR) { Serial.println("Err: Distance Sensor Disabled"); ready = false; }
    if (!ENABLE_TACTILE)         { Serial.println("Err: Tactile Sensor Disabled"); ready = false; }
    if (!ENABLE_ENCODER)         { Serial.println("Err: Encoder Disabled"); ready = false; }
    if (!ENABLE_IMU)             { Serial.println("Err: IMU Disabled"); ready = false; }
    return ready;
}

void handleControlInputs(float speedLimit, bool preciseRotation) {
    // 1. Baca Controller
    int vx = controller.getAxisLX();
    int vy = -controller.getAxisLY(); // Invert Y untuk maju standar (Fallback)
    int w  = controller.getAxisRX();
    
    // LOGIKA GAS & REM (Refined Racing Style)
    // ---------------------------------------------------------
    // R1 = Gas Cepat (Turbo)
    // R2 = Gas Lambat (Santai)
    // L2 = Rem (Mundur Analog)
    
    int gasFast = controller.buttonR1() ? 255 : 0; 
    int gasSlow = controller.buttonR2() ? 100 : 0; 
    int brake   = controller.getAnalogL2();        
    
    // Log Keypad Drive
    if (gasFast > 0) Serial.println("Drive: MAJU CEPAT (R1)");
    else if (gasSlow > 0) Serial.println("Drive: MAJU LAMBAT (R2)");
    else if (brake > 10) {
        Serial.printf("Drive: REM / MUNDUR (L2: %d)\n", brake);
    }
    
    if (brake > 10) { 
        vy = -brake; // Rem prioritas utama (Safety)
    } else if (gasFast > 0) {
        vy = gasFast; 
    } else if (gasSlow > 0) {
        vy = gasSlow;
    }
    // Jika tidak ada input R1/R2/L2, vy ikut Analog Kiri (Hybrid)
    // ---------------------------------------------------------
    
    // Debug Analog Direction (Human Readable)
    if (abs(vx) > 50 || abs(vy) > 50) {
        String dir = "";
        if (vy > 50) {
            if (vx > 50) dir = "SERONG KANAN DEPAN";
            else if (vx < -50) dir = "SERONG KIRI DEPAN";
            else dir = "MAJU";
        } else if (vy < -50) {
            if (vx > 50) dir = "SERONG KANAN BELAKANG";
            else if (vx < -50) dir = "SERONG KIRI BELAKANG";
            else dir = "MUNDUR";
        } else {
            if (vx > 50) dir = "GESER KANAN";
            else if (vx < -50) dir = "GESER KIRI";
        }
        
        if (dir != "") {
             Serial.println("Analog Kiri: " + dir);
        }
    }
    
    if (abs(w) > 50) {
        if (w > 0) Serial.println("Analog Kanan: PUTAR KANAN");
        else Serial.println("Analog Kanan: PUTAR KIRI");
    }
    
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
    // 4. Manipulator: HOLD-TO-RUN Logic
    // ---------------------------------------------------------
    // Lifter
    if (controller.buttonTriangle()) {
        Serial.println("Btn: Segitiga (Lift UP)");
        arm.liftUp();
    } else if (controller.buttonCross()) {
        Serial.println("Btn: Silang (Lift DOWN)");
        arm.liftDown();
    } else {
        arm.stopLift(); // Berhenti jika tidak ditekan
    }
    
    // Gripper
    if (controller.buttonSquare()) {
        Serial.println("Btn: Kotak (Gripper CLOSE)");
        arm.closeGripper();
    } else if (controller.buttonCircle()) {
        Serial.println("Btn: Lingkaran (Gripper OPEN)");
        arm.openGripper();
    } else {
        arm.stopGripper(); // Berhenti jika tidak ditekan (Perlu implementasi di Manipulator.h/cpp)
    }
    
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
    
    controller.begin();
    buzzer.begin();
    buzzer.playBoot();

    // ================================================================
    // PILIHAN MODE KONEKSI (VIA SERIAL MONITOR)
    // ================================================================
    const uint8_t* addr = BP32.localBdAddress();
    Serial.println("\n==================================");
    Serial.println("ARCHON V1 - CONTROLLER SETUP");
    Serial.printf("ESP32 MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\n", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
    Serial.println("----------------------------------");
    Serial.println("Pilih MODE (Ketik 1 atau 2):");
    Serial.println("[1] MODE BARU (Hapus History -> Untuk Pairing Stick Baru)");
    Serial.println("[2] MODE LAMA (Keep History  -> Untuk Reconnect Stick Lama)");
    Serial.println("==================================\n");

    // Tunggu input user (Timeout 5 detik, default ke Mode 2)
    unsigned long startTime = millis();
    bool modeSelected = false;
    int lastRemaining = -1;
    
    while (millis() - startTime < 5000) {
        // Update Countdown tiap detik
        int remaining = 5 - (millis() - startTime) / 1000;
        if (remaining != lastRemaining) {
            lastRemaining = remaining;
            Serial.printf("Menunggu Input... (%ds)\n", remaining);
            
            // Tampilkan di OLED
            char oledBuf[20];
            snprintf(oledBuf, sizeof(oledBuf), "PILIH: %ds", remaining);
            display.showState(oledBuf); 
        }

        if (Serial.available()) {
            char choice = Serial.read();
            if (choice == '1') {
                Serial.println(">> MODE 1 DIPILIH: Menghapus Pairing Lama...");
                controller.clearKeys();
                modeSelected = true;
                break;
            } else if (choice == '2') {
                Serial.println(">> MODE 2 DIPILIH: Melanjutkan Pairing Lama...");
                modeSelected = true;
                break;
            }
        }
    }
    
    if (!modeSelected) {
        Serial.println(">> WAKTU HABIS. Default: MODE 2 (Lanjutkan)");
    }
    
    // Init Hardware Lain
    driveSystem.begin();
    arm.begin();
    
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
                Serial.println("Controller Terhubung!");
                buzzer.playConnected();
                changeState(STATE_READY);
            }
            // Tambahan: Print titik setiap detik agar tahu robot masih hidup
            static unsigned long lastPrint = 0;
            if (millis() - lastPrint > 1000) {
                Serial.print(".");
                lastPrint = millis();
            }
            break;
            
        case STATE_READY:
            // L1 = Masuk ke MANUAL
            if (controller.buttonL1()) {
                Serial.println("Btn: L1 (Masuk MANUAL)");
                changeState(STATE_MANUAL);
                delay(300);
            }
            break;
            
        case STATE_MANUAL:
            handleControlInputs(1.0, false);
            
            // L1 = Coba Masuk AUTO
            if (controller.buttonL1()) {
                Serial.println("Btn: L1 (Cek Sensor untuk AUTO...)");
                if (checkAllSensorsReady()) {
                    changeState(STATE_AUTO_MODE);
                } else {
                    Serial.println(">> GAGAL: Sensor tidak lengkap!");
                    buzzer.playDisconnected(); // Bunyi error
                    // Tetap di MANUAL
                }
                delay(500);
            }
            if (controller.buttonSelect()) {
                Serial.println("Btn: SELECT (Reset ke READY)");
                changeState(STATE_READY);
            }
            break;
            
        case STATE_AUTO_MODE:
             // Di sini algoritma otomatis berjalan (Placeholder)
             // Untuk membatalkan, tekan L1 atau Select
             if (controller.buttonL1() || controller.buttonSelect()) {
                 Serial.println("Btn: L1/Select (Keluar AUTO -> READY)");
                 driveSystem.stop(); // Safety stop
                 changeState(STATE_READY);
                 delay(300);
             }
             break;
             
        case STATE_ERROR:
             driveSystem.stop();
             arm.stopLift();
             if (controller.buttonSelect()) changeState(STATE_READY); // Reset
             break;
    }
}
