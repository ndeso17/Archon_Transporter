#ifndef DISTANCE_SENSOR_H
#define DISTANCE_SENSOR_H

#include <Arduino.h>
#include "RobotConfig.h"

class DistanceSensor {
public:
    DistanceSensor();
    void begin();
    
    // Mengembalikan jarak dalam CM. Mengembalikan -1 jika di luar jangkauan atau error.
    float readDistanceCM();
    
    // Mengembalikan true jika objek lebih dekat dari threshold
    bool isObstacleNear(float thresholdCM);

private:
    // Menggunakan logika dasar HC-SR04
    const int TIMEOUT = 20000; // Timeout untuk pulseIn (mikrodetik)
};

#endif
