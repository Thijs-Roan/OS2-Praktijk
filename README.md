# OS2 Praktijk

<img src="ons.webp" width="500" alt="Thijs en Roan">

**Thijs & Roan** - Groep 10

Practicumopdrachten voor OS2, Hanze jaar 2.

## Structuur

- `C/` - de C-opdrachten per week, met per opdracht een eigen map
- `Linux/` - het Linux-practicum per week, met Markdown-verslag en screenshots
- `OS ESP/` - de ESP32-opdrachten per week (PlatformIO)
- `ons.webp` - de teamfoto hierboven

## C

Per week staat de weektaak (PDF) in de weekmap en heeft elke opdracht een eigen
`Opdracht X`-map met de `.c`-bestanden.

- `Week 1/` - opdracht 1 t/m 4
- `Week 2/` - opdracht 1 t/m 3: arrays, strings en structures
- `Week 3/` - Nog op to-do

## Linux

Elke week heeft een Markdown-verslag met de gebruikte commando's, de uitleg en
de screenshots als bewijs.

- `Week 1/` - basisvaardigheden, verslag in `linux_week1.md`
- `Week 2/` - bash scripting, verslag in `linux_week2.md` met het script
  `foto_organiseer.sh`

## OS ESP

De ESP32-opdrachten staan per week in een eigen map. De broncode staat in
`Week N/src/weekN-M/`, zodat elke opdracht zijn eigen `setup()` en `loop()`
heeft.

- `Week 1/` - FreeRTOS setup, taken, WiFi en conditionals (`week1-1.txt` t/m
  `week1-4.ino`)
- `Week 2/` - semaphores, interrupts en hardware timers
- `Week 3/` - Nog op to-do
- `Extra opdrachtjes die we zelf hebben verzonnen/` - dingen die we naast de
  opdrachten hebben gebouwd, zoals het `Schermpje` (tekst, foto en video op een
  OLED-display)

## Bouwen

De ESP-opdrachten bouwen met PlatformIO. Elke opdracht heeft een eigen
omgeving in `platformio.ini`, bijvoorbeeld `week1-2`:

```bash
pio run -e week1-2
pio run -e week1-2 -t upload
```

Het script `select_src.py` kiest daarbij automatisch de juiste bronmap
(`OS ESP/Week N/src/weekN-M/`) op basis van de gekozen omgeving
