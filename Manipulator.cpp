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
    openGripper(); // Buka default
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
    gripperServo.write(OPEN_ANGLE);
}

void Manipulator::closeGripper() {
    gripperServo.write(CLOSE_ANGLE);
}

void Manipulator::setGripperAngle(int angle) {
    // Penjepit keamanan (Safety clamp)
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;
    gripperServo.write(angle);
}
