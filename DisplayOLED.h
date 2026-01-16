#ifndef DISPLAY_OLED_H
#define DISPLAY_OLED_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "RobotConfig.h"

class DisplayOLED {
public:
    DisplayOLED();
    void begin();
    
    // Layar (Screens)
    void showBootLogo();
    void showPairing();
    void showReady();
    void showState(String stateName, String subText = "");
    void showError(String msg);
    
private:
    Adafruit_SSD1306 display;
    
    // Bitmap (disimpan private atau internal)
    static const unsigned char PROGMEM robot_logo[];
    static const unsigned char PROGMEM univ_logo[];
};

#endif
