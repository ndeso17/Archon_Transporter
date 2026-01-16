#ifndef TACTILE_SENSOR_H
#define TACTILE_SENSOR_H

#include <Arduino.h>
#include "RobotConfig.h"

class TactileSensor {
public:
    TactileSensor(int pin, bool activeLow = true);
    void begin();
    
    // Mengembalikan true jika ditekan
    bool isPressed();

private:
    int _pin;
    bool _activeLow;
};

#endif
