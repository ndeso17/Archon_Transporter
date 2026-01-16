#include "MecanumDrive.h"

MecanumDrive::MecanumDrive() {}

void MecanumDrive::begin() {
    pinMode(LF_IN1, OUTPUT); pinMode(LF_IN2, OUTPUT); pinMode(LF_EN, OUTPUT);
    pinMode(LB_IN1, OUTPUT); pinMode(LB_IN2, OUTPUT); pinMode(LB_EN, OUTPUT);
    pinMode(RF_IN1, OUTPUT); pinMode(RF_IN2, OUTPUT); pinMode(RF_EN, OUTPUT);
    pinMode(RB_IN1, OUTPUT); pinMode(RB_IN2, OUTPUT); pinMode(RB_EN, OUTPUT);
    stop();
}

void MecanumDrive::setMotor(int in1, int in2, int en, int speed) {
    if (speed > 255) speed = 255;
    if (speed < -255) speed = -255;

    if (speed > 0) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
        analogWrite(en, speed);
    } else if (speed < 0) {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
        analogWrite(en, -speed);
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
        analogWrite(en, 0);
    }
}

void MecanumDrive::stop() {
    setMotor(LF_IN1, LF_IN2, LF_EN, 0);
    setMotor(LB_IN1, LB_IN2, LB_EN, 0);
    setMotor(RF_IN1, RF_IN2, RF_EN, 0);
    setMotor(RB_IN1, RB_IN2, RB_EN, 0);
}

void MecanumDrive::drive(int vx, int vy, int omega, float speedFactor) {
    // Batasan input
    vx = constrain(vx, -255, 255);
    vy = constrain(vy, -255, 255);
    omega = constrain(omega, -255, 255);

    // Inverse Kinematics untuk Mecanum
    // FL = Vy + Vx + W
    // FR = Vy - Vx - W
    // RL = Vy - Vx + W
    // RR = Vy + Vx - W
    
    // CATATAN: Cek polaritas motor disini. Jika motor berputar terbalik, negasikan nilainya.
    // Mengasumsikan konfigurasi standar:
    float fl = vy + vx + omega;
    float fr = vy - vx - omega; 
    float rl = vy - vx + omega;
    float rr = vy + vx - omega;

    // Normalisasi
    float maxVal = max(abs(fl), max(abs(fr), max(abs(rl), abs(rr))));
    if (maxVal > 255.0) {
        fl = (fl / maxVal) * 255.0;
        fr = (fr / maxVal) * 255.0;
        rl = (rl / maxVal) * 255.0;
        rr = (rr / maxVal) * 255.0;
    }

    // Terapkan batas kecepatan global (Keselamatan/Presisi)
    fl *= speedFactor;
    fr *= speedFactor;
    rl *= speedFactor;
    rr *= speedFactor;

    setMotor(LF_IN1, LF_IN2, LF_EN, (int)fl);
    setMotor(RF_IN1, RF_IN2, RF_EN, (int)fr); 
    setMotor(LB_IN1, LB_IN2, LB_EN, (int)rl);
    setMotor(RB_IN1, RB_IN2, RB_EN, (int)rr);
}
