// tekst.ino - Tekst tonen op een 7-pins SPI OLED-schermpje (SSD1306, 128x64).
// Gebruikt de bibliotheek U8g2 (https://github.com/olikraus/u8g2).
//
// Aansluitschema (schermpje -> ESP32):
//   GND -> GND
//   VDD -> 3V3
//   SCK -> GPIO 18   (SPI-klok, vaste hardware-pin)
//   SDA -> GPIO 23   (SPI-data / MOSI, vaste hardware-pin)
//   RES -> GPIO 21   (reset)
//   DC  -> GPIO 17   (data/commando)
//   CS  -> GPIO 5    (chip select, op het schermpje "TS"/"CS"; zie ../Pinout.md)
#include <U8g2lib.h>
#include <SPI.h>

#define PIN_CS  5
#define PIN_DC  17
#define PIN_RES 21

// Hardware-SPI: SCK (18) en MOSI/SDA (23) liggen vast, CS, DC en RES zijn instelbaar
U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI scherm(U8G2_R0, PIN_CS, PIN_DC, PIN_RES);

static unsigned teller = 0;

void setup() {
  scherm.begin();  // scherm initialiseren
}

void loop() {
  scherm.clearBuffer();                          // buffer leegmaken
  scherm.setFont(u8g2_font_ncenB10_tr);          // lettertype kiezen
  scherm.drawStr(0, 20, "Hallo Thijs!");         // tekst op positie (x=0, y=20)
  scherm.setCursor(0, 45);
  scherm.print("Teller: ");
  scherm.print(teller++);                        // teller laat zien dat het scherm ververst
  scherm.sendBuffer();                           // buffer naar het scherm sturen
  delay(1000);
}
