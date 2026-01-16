#ifndef IMU_SENSOR_H
#define IMU_SENSOR_H

#include <Arduino.h>
#include <Wire.h>
#include "RobotConfig.h"

// Asumsi MPU6050 untuk penggunaan standar
// Jika perpustakaan tidak tersedia, kita bungkus panggilan Wire generik atau mock

class IMUSensor {
public:
    IMUSensor();
    void begin();
    
    float getYaw();
    float getPitch();
    float getRoll();
    
    bool isTiltDanger(); // Mengembalikan true jika pitch/roll melebihi sudut aman

private:
    const int MPU_ADDR = 0x68;
    float yaw, pitch, roll;
    
    void readData();
};

#endif
