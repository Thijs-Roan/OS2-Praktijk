// week1-3.ino - Verbinden met WiFi, met SSID en wachtwoord uit een headerbestand.
// Gebaseerd op het voorbeeld "wifi_voorbeeld.ino" van BrightSpace.
#include <WiFi.h>
#include "week1-3.h"

// Maakt verbinding met het netwerk en wacht tot dat gelukt is.
void WiFi_connect() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    printf(".");  // voortgang tijdens het verbinden
  }
  printf(" CONNECTED\r\n");
}

void setup() {
  WiFi_connect();
}

void loop() {
  // Na het verbinden hoeft er niets meer te gebeuren.
}
