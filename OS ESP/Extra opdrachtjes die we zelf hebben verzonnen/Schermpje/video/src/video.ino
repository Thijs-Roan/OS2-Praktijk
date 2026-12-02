// video.ino - Speelt een korte video (frames uit video.h) af op het 7-pins SPI OLED-schermpje.
// Aansluiting: zie ../Pinout.md (SCK=18, SDA=23, RES=21, DC=17, CS=5).
#include <U8g2lib.h>
#include <SPI.h>
#include "video.h"

#define PIN_CS  5
#define PIN_DC  17
#define PIN_RES 21

U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI scherm(U8G2_R0, PIN_CS, PIN_DC, PIN_RES);

void setup() {
  scherm.begin();
  scherm.setBusClock(8000000);  // 8 MHz SPI-klok: snel genoeg voor 25 beeldjes per seconde
}

void loop() {
  unsigned long start = millis();
  for (int f = 0; f < VIDEO_FRAMES; f++) {
    scherm.clearBuffer();
    scherm.drawXBMP(0, 0, 128, 64, video_frames[f]);  // frame f in de buffer zetten
    scherm.sendBuffer();                              // naar het scherm sturen

    // Wacht tot dit frame aan de beurt was, zodat de snelheid 25 fps blijft
    unsigned long doel = start + (unsigned long)(f + 1) * 1000UL / VIDEO_FPS;
    while (millis() < doel) { delay(1); }
  }
}
