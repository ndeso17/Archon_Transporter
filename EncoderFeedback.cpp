#include "EncoderFeedback.h"

EncoderFeedback::EncoderFeedback() {
    for (int i=0; i<4; i++) counts[i] = 0;
}

void EncoderFeedback::begin() {
    // Setup pin encoder jika didefinisikan
    // Saat ini placeholder
}

void EncoderFeedback::update() {
    // Harusnya dipanggil jika menghitung pulsa manual tanpa interrupt
}

float EncoderFeedback::getRPM(int motorIndex) {
    // Mengembalikan nilai dummy atau perhitungan
    // Idealnya ini membaca delta-counts / delta-time
    return 0.0;
}

void EncoderFeedback::reset() {
     for (int i=0; i<4; i++) counts[i] = 0;
}
