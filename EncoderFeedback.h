#ifndef ENCODER_FEEDBACK_H
#define ENCODER_FEEDBACK_H

#include <Arduino.h>
#include "RobotConfig.h"

/*
 * CATATAN: Untuk dukungan encoder multi-motor dalam interrupt, biasanya instance statis
 * atau wrapper ISR global diperlukan. Untuk struktur yang disederhanakan, kelas ini mengasumsikan
 * pendekatan berbasis polling atau PCNT (Pulse Counter) jika tersedia, atau hanya implementasi placeholder
 * karena kontrol closed-loop presisi bukan kebutuhan utama untuk modul "Assist".
 *
 * Kami akan mengimplementasikan antarmuka mockable di sini untuk kelengkapan.
 */

class EncoderFeedback {
public:
    EncoderFeedback();
    void begin();
    
    // Panggil dalam loop sesering mungkin jika polling
    void update(); 
    
    float getRPM(int motorIndex); // 0=LF, 1=LB, 2=RF, 3=RB
    void reset();

private:
   // Placeholder penghitung internal
   long counts[4];
};

#endif
