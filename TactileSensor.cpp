#include "TactileSensor.h"

TactileSensor::TactileSensor(int pin, bool activeLow) {
    _pin = pin;
    _activeLow = activeLow;
}

void TactileSensor::begin() {
    if (_activeLow) {
        pinMode(_pin, INPUT_PULLUP);
    } else {
        pinMode(_pin, INPUT); // Mengharapkan pulldown internal atau wiring eksternal
    }
}

bool TactileSensor::isPressed() {
    int val = digitalRead(_pin);
    if (_activeLow) {
        return (val == LOW);
    } else {
        return (val == HIGH);
    }
}
