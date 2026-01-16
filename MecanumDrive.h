#ifndef MECANUM_DRIVE_H
#define MECANUM_DRIVE_H

#include <Arduino.h>
#include "RobotConfig.h"

class MecanumDrive {
public:
    MecanumDrive();
    void begin();
    
    // Vy = Maju/Mundur, Vx = Geser Samping (Strafe), Omega = Putar
    void drive(int vx, int vy, int omega, float speedFactor = 1.0);
    
    void stop();

private:
    void setMotor(int in1, int in2, int en, int speed);
};

#endif
