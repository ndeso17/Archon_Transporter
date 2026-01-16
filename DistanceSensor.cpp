#include "DistanceSensor.h"

DistanceSensor::DistanceSensor() {}

void DistanceSensor::begin() {
    pinMode(ULTRASONIC_TRIG, OUTPUT);
    pinMode(ULTRASONIC_ECHO, INPUT);
    digitalWrite(ULTRASONIC_TRIG, LOW);
}

float DistanceSensor::readDistanceCM() {
    // Hasilkan 10us Pulse
    digitalWrite(ULTRASONIC_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRASONIC_TRIG, LOW);
    
    // Ukur durasi
    long duration = pulseIn(ULTRASONIC_ECHO, HIGH, TIMEOUT);
    
    if (duration == 0) return -1.0; // Timeout
    
    // Hitung jarak: Kecepatan suara = 340m/s = 0.034 cm/us
    // jarak = (durasi * 0.034) / 2
    return (duration * 0.0343) / 2.0;
}

bool DistanceSensor::isObstacleNear(float thresholdCM) {
    float d = readDistanceCM();
    if (d > 0 && d < thresholdCM) {
        return true;
    }
    return false;
}
