// foto.ino - Toont een foto (zwart-wit bitmap uit foto.h) op het 7-pins SPI OLED-schermpje.
// Aansluiting: zie ../Pinout.md (SCK=18, SDA=23, RES=21, DC=17, CS=5).
#include <U8g2lib.h>
#include <SPI.h>
#include "foto.h"

#define PIN_CS  5
#define PIN_DC  17
#define PIN_RES 21

U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI scherm(U8G2_R0, PIN_CS, PIN_DC, PIN_RES);

void setup() {
  scherm.begin();
  scherm.clearBuffer();
  // Bitmap tekenen op positie (0,0) over het hele scherm
  scherm.drawXBMP(0, 0, FOTO_BREEDTE, FOTO_HOOGTE, foto_bits);
  scherm.sendBuffer();
}

void loop() {
  // Niets te doen: de foto blijft staan.
}
