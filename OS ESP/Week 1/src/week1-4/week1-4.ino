// week1-4.ino - basic_tasks uitgebreid met suspend/resume.
// Bron: voorbeeld "basic_tasks.ino" uit "FreeRTOS for ESP32-Arduino"
// (Warren Gay, hoofdstuk 2, MIT-licentie). De suspend/resume-code is eigen werk.

// Pas deze defines aan als je andere GPIO-pinnen voor de LEDs wilt gebruiken
#define LED1 2
#define LED2 4
#define LED3 16

// Gegevens per LED
struct s_led {
  byte gpio;           // GPIO-nummer van de LED
  byte state;          // huidige stand (0 = uit, 1 = aan)
  unsigned napms;      // knipperinterval in ms
  TaskHandle_t taskh;  // handle van de bijbehorende taak
};

static s_led leds[3] = {
  { LED1, 0, 500, 0 },
  { LED2, 0, 200, 0 },
  { LED3, 0, 750, 0 }
};

// Taak die één LED laat knipperen
static void led_task_func(void *argp) {
  s_led *ledp = (s_led *)argp;
  unsigned stack_hwm = 0, temp;

  delay(1000);  // wacht tot setup() klaar is, zodat de tekst niet door elkaar loopt

  for (;;) {
    digitalWrite(ledp->gpio, ledp->state ^= 1);  // LED omschakelen
    temp = uxTaskGetStackHighWaterMark(nullptr);  // vrije stack (minimum tot nu toe)
    if (!stack_hwm || temp < stack_hwm) {
      stack_hwm = temp;
      printf("Task for gpio %d has stack hwm %u\n", ledp->gpio, stack_hwm);
    }
    delay(ledp->napms);
  }
}

void setup() {
  int app_cpu = 0;

  delay(500);  // even wachten op de seriële verbinding

  app_cpu = xPortGetCoreID();
  printf("app_cpu is %d (%s core)\n", app_cpu, app_cpu > 0 ? "Dual" : "Single");

  printf("LEDs on gpios: ");
  for (auto &led : leds) {
    pinMode(led.gpio, OUTPUT);
    digitalWrite(led.gpio, LOW);
    xTaskCreatePinnedToCore(led_task_func, "led_task", 2048, &led, 1,
                            &led.taskh, app_cpu);
    printf("%d ", led.gpio);
  }
  putchar('\n');
}

// Seconden sinds setup(); loop() tikt één keer per seconde
static unsigned seconds = 0;

void loop() {
  delay(1000);
  seconds++;

  // Op 10, 13 en 16 s wordt LED-taak 0, 1 en 2 gesuspend (één per 3 s)
  if (seconds >= 10 && seconds <= 16 && (seconds - 10) % 3 == 0) {
    int idx = (seconds - 10) / 3;
    vTaskSuspend(leds[idx].taskh);
    printf("Taak %d (gpio %d) gesuspend op %u s\n", idx, leds[idx].gpio, seconds);
  }

  // Op 19 s worden alle taken weer geresumed
  if (seconds == 19) {
    for (auto &led : leds) {
      vTaskResume(led.taskh);
    }
    printf("Alle taken geresumed op %u s\n", seconds);
  }
}
