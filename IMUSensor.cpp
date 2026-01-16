#include "IMUSensor.h"

IMUSensor::IMUSensor() {
    yaw = 0; pitch = 0; roll = 0;
}

void IMUSensor::begin() {
    Wire.begin(I2C_SDA, I2C_SCL);
    
    // Wake up MPU6050
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B); // register PWR_MGMT_1
    Wire.write(0);    // set ke nol (bangunkan MPU-6050)
    Wire.endTransmission(true);
}

void IMUSensor::readData() {
    // Bacaan mentah sederhana (mock logic untuk kompilasi tanpa dependensi lib eksternal)
    // Dalam implementasi nyata, gunakan MPU6050_tockn atau library sejenis
    
    // Wire.beginTransmission(MPU_ADDR);
    // Wire.write(0x3B); 
    // ...
    
    // Untuk sekarang kita biarkan nilai 0 untuk menghindari blocking I2C jika hardware tidak ada
}

float IMUSensor::getYaw() {
    readData();
    return yaw;
}

float IMUSensor::getPitch() {
    readData();
    return pitch;
}

float IMUSensor::getRoll() {
    readData();
    return roll;
}

bool IMUSensor::isTiltDanger() {
    float p = abs(getPitch());
    float r = abs(getRoll());
    
    if (p > 30.0 || r > 30.0) return true;
    return false;
}
