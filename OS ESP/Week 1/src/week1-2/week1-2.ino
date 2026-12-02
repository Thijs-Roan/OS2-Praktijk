// week1-2.ino - Hello World om te testen of de ESP32-toolchain werkt.
// loop() draait als FreeRTOS-taak, dus we printen elke seconde een regel.

void setup() {
  // Niets nodig: printf stuurt de tekst naar de standaard seriële console.
}

void loop() {
  delay(1000);                 // wacht één seconde
  printf("Hello World!\r\n");  // zichtbaar in de serial monitor
}
