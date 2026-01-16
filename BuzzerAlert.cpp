#include "BuzzerAlert.h"

BuzzerAlert::BuzzerAlert() {
    remainingBeeps = 0;
    nextToggleTime = 0;
    state = false;
    isWarningMode = false;
    interval = 100;
}

void BuzzerAlert::begin() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

void BuzzerAlert::startPattern(int count, int duration) {
    if (count <= 0) return;
    remainingBeeps = count * 2; // On + Off = 2 aksi per beep
    interval = duration;
    nextToggleTime = millis();
    state = false;
    isWarningMode = false;
}

void BuzzerAlert::playConnected() {
    startPattern(2, 100);
}

void BuzzerAlert::playDisconnected() {
    startPattern(3, 400);
}

void BuzzerAlert::playBoot() {
    startPattern(1, 200);
}

void BuzzerAlert::playWarning() {
    if (isWarningMode) return; // Sudah dalam mode peringatan
    isWarningMode = true;
    interval = 100;
    nextToggleTime = millis();
    state = false;
}

void BuzzerAlert::update() {
    if (remainingBeeps > 0 || isWarningMode) {
        if (millis() >= nextToggleTime) {
            nextToggleTime = millis() + interval;
            state = !state;
            digitalWrite(BUZZER_PIN, state ? HIGH : LOW);
            
            if (!isWarningMode) {
                remainingBeeps--;
                if (remainingBeeps == 0) {
                    digitalWrite(BUZZER_PIN, LOW);
                }
            }
        }
    }
}
