#include "Manipulator.h"

Manipulator::Manipulator() {}

void Manipulator::begin() {
    // Setup Lifter
    pinMode(LIFT_IN1, OUTPUT);
    pinMode(LIFT_IN2, OUTPUT);
    pinMode(LIFT_EN, OUTPUT);
    stopLift();

    // Setup Gripper
    gripperServo.attach(GRIPPER_PIN);
    currentAngle = OPEN_ANGLE; // Default awal
    gripperServo.write(currentAngle);
}

void Manipulator::setLiftMotor(int speed) {
    if (speed > 255) speed = 255;
    if (speed < -255) speed = -255;

    if (speed > 0) {
        digitalWrite(LIFT_IN1, HIGH);
        digitalWrite(LIFT_IN2, LOW);
        analogWrite(LIFT_EN, speed);
    } else if (speed < 0) {
        digitalWrite(LIFT_IN1, LOW);
        digitalWrite(LIFT_IN2, HIGH);
        analogWrite(LIFT_EN, -speed);
    } else {
        digitalWrite(LIFT_IN1, LOW);
        digitalWrite(LIFT_IN2, LOW);
        analogWrite(LIFT_EN, 0);
    }
}

void Manipulator::liftUp(int speed) {
    setLiftMotor(abs(speed));
}

void Manipulator::liftDown(int speed) {
    setLiftMotor(-abs(speed));
}

void Manipulator::stopLift() {
    setLiftMotor(0);
}

void Manipulator::openGripper() {
    // Gerak perlahan ke arah OPEN (Decrement Angle)
    if (currentAngle > OPEN_ANGLE) {
        currentAngle -= 2; // Kecepatan gerak (bisa disesuaikan)
        if (currentAngle < OPEN_ANGLE) currentAngle = OPEN_ANGLE;
        gripperServo.write(currentAngle);
        delay(10); // Sedikit delay agar tidak terlalu instan (Opsional)
    }
}

void Manipulator::closeGripper() {
    // Gerak perlahan ke arah CLOSE (Increment Angle)
    if (currentAngle < CLOSE_ANGLE) {
        currentAngle += 2; 
        if (currentAngle > CLOSE_ANGLE) currentAngle = CLOSE_ANGLE;
        gripperServo.write(currentAngle);
        delay(10);
    }
}

void Manipulator::stopGripper() {
    // Tidak melakukan apa-apa karena servo otomatis diam di posisi terakhir
    // Opsi: gripperServo.detach() jika ingin hemat daya, tapi capit bisa lepas
}

void Manipulator::setGripperAngle(int angle) {
    // Penjepit keamanan (Safety clamp)
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;
    currentAngle = angle;
    gripperServo.write(currentAngle);
}
