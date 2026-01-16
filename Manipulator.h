#ifndef MANIPULATOR_H
#define MANIPULATOR_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "RobotConfig.h"

class Manipulator {
public:
    Manipulator();
    void begin();
    
    // Gripper
    void openGripper(); // Panggil berulang untuk gerak
    void closeGripper(); // Panggil berulang untuk gerak
    void stopGripper(); // Detach atau diam
    void setGripperAngle(int angle);
    
    // Lifter
    void liftUp(int speed = 255);
    void liftDown(int speed = 255);
    void stopLift();

private:
    Servo gripperServo;
    int currentAngle; // Sudut saat ini
    const int OPEN_ANGLE = 90;
    const int CLOSE_ANGLE = 180;
    
    void setLiftMotor(int speed);
};

#endif
