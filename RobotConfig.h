#ifndef ROBOT_CONFIG_H
#define ROBOT_CONFIG_H

#include <Arduino.h>

// ===================================================================================
// MOTOR PINS (L298N)
// ===================================================================================

// Kiri Depan
#define LF_IN1 26
#define LF_IN2 27
#define LF_EN  14

// Kiri Belakang
#define LB_IN1 25
#define LB_IN2 33
#define LB_EN  32

// Kanan Depan
#define RF_IN1 16
#define RF_IN2 17
#define RF_EN  4

// Kanan Belakang
#define RB_IN1 18
#define RB_IN2 19
#define RB_EN  2

// Lifter
#define LIFT_IN1 5
#define LIFT_IN2 23
#define LIFT_EN  13

// ===================================================================================
// SERVO PINS
// ===================================================================================
#define GRIPPER_PIN 15

// ===================================================================================
// I2C PINS (OLED, IMU)
// ===================================================================================
#define I2C_SDA 21
#define I2C_SCL 22

// ===================================================================================
// SENSOR PINS
// ===================================================================================
#define BUZZER_PIN 12

// Pin placeholder untuk sensor masa depan (Sesuaikan jika perlu)
#define ULTRASONIC_TRIG 34 // Pin input-only biasanya tidak bagus untuk Trig, cek pinout ESP32
#define ULTRASONIC_ECHO 35 // Pin input-only

// ===================================================================================
// CONSTANTS
// ===================================================================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

#endif // ROBOT_CONFIG_H
