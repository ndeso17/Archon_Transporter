#ifndef BUZZER_ALERT_H
#define BUZZER_ALERT_H

#include <Arduino.h>
#include "RobotConfig.h"

class BuzzerAlert {
public:
    BuzzerAlert();
    void begin();
    void update();
    
    void playConnected();    // 2x 100ms
    void playDisconnected(); // 3x 500ms
    void playBoot();         // 1x 200ms
    void playWarning();      // Beep pendek berkelanjutan (butuh pemanggilan loop)

private:
    int remainingBeeps;
    unsigned long nextToggleTime;
    int interval;
    bool state;
    bool isWarningMode;
    
    void startPattern(int count, int duration);
};

#endif
