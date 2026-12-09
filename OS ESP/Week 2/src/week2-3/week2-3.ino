// week2-3.ino - Hydraulic press (press2.ino, listing 3-3 of "FreeRTOS for ESP32",
// MIT License) extended with WiFi + NTP and an audit_queue that stores a
// timestamp for the last 200 activations of the press.
#include <WiFi.h>
#include "week2-3.h"
#include "esp_sntp.h"

// LED is active high
#define GPIO_LED 12
#define GPIO_BUTTONL 25
#define GPIO_BUTTONR 26

// Number of activations remembered in the audit queue
#define AUDIT_QUEUE_LENGTH 200

static QueueHandle_t queue;        // button events (debounce -> press)
static QueueHandle_t audit_queue;  // timestamps of press activations
static const int reset_press = -998;

// constants for SNTP client
const char* ntpServer = "nl.pool.ntp.org";

// size of one timestamp string (also the item size of audit_queue)
const int glob_buf_size = (64 * sizeof(char));

// Connect to WiFi using the credentials from week2-3.h
void WiFi_connect() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    printf(".");
  }
  printf(" CONNECTED\r\n");
}

// connect with NTP server and set the real time clock
void SNTP_connect() {
  const time_t old_past = 1577836800;  // 2020-01-01T00:00:00Z
  printf("\r\nConnect to SNTP server\r\n");

  sntp_setoperatingmode(SNTP_OPMODE_POLL);
  sntp_setservername(0, ntpServer);
  sntp_init();
  // time zone for the Netherlands (CET/CEST with daylight saving time)
  setenv("TZ", "CET-1CEST-2,M3.5.0/02:00:00,M10.5.0/03:00:00", 1);
  tzset();

  bool connected = false;
  while (!connected) {
    delay(500);
    time_t now;
    // without NTP connection time() returns a date near 1970
    if (time(&now) < old_past) {
      printf(".");
    } else {
      printf(" CONNECTED\r\n");
      connected = true;
    }
  }
}

// get current time as text in time_buf
void getLocalTime(char *time_buf, int time_buf_size) {
  time_t now;
  struct tm timeinfo;
  time(&now);
  localtime_r(&now, &timeinfo);
  strftime(time_buf, time_buf_size, "%c", &timeinfo);
  return;
}

// Store a timestamp in audit_queue. When the queue is full the oldest
// timestamp is removed first, so the queue always holds the newest 200.
static void audit_log(const char *timestamp) {
  char dropped[64];
  if (xQueueSendToBack(audit_queue, timestamp, 0) != pdPASS) {
    // queue full: remove the oldest item (front) and try again
    xQueueReceive(audit_queue, dropped, 0);
    BaseType_t s = xQueueSendToBack(audit_queue, timestamp, 0);
    assert(s == pdPASS);
  }
}

//
// Button Debouncing task:
//
static void debounce_task(void *argp) {
  unsigned button_gpio = *(unsigned *)argp;
  uint32_t level, state = 0;
  uint32_t mask = 0x7FFFFFFF;
  int event, last = -999;

  for (;;) {
    level = !digitalRead(button_gpio);
    state = (state << 1) | level;
    if ((state & mask) == mask)
      event = button_gpio;  // Press
    else
      event = -button_gpio;  // Release

    if (event != last) {
      if (xQueueSendToBack(queue, &event, 0) == pdPASS) {
        last = event;
      } else if (event < 0) {
        // Queue full, and we need to send a release event:
        // send a reset_press event instead.
        do {
          xQueueReset(queue);  // Empty queue
        } while (xQueueSendToBack(queue, &reset_press, 0) != pdPASS);
        last = event;
      }
    }
    taskYIELD();
  }
}

//
// Hydraulic Press Task (LED)
//
static void press_task(void *argp) {
  static const uint32_t enable = (1 << GPIO_BUTTONL)
                                 | (1 << GPIO_BUTTONR);
  BaseType_t s;
  int event;
  uint32_t state = 0;
  bool active = false;   // true while the press is activated
  char time_buf[64];     // timestamp of the current activation

  // Make sure press is OFF
  digitalWrite(GPIO_LED, LOW);

  for (;;) {
    s = xQueueReceive(queue, &event, portMAX_DELAY);
    assert(s == pdPASS);

    if (event == reset_press) {
      digitalWrite(GPIO_LED, LOW);
      state = 0;
      active = false;
      printf("RESET!!\n");
      continue;
    }

    if (event >= 0) {
      state |= 1 << event;   // Button press
    } else {
      state &= ~(1 << -event);  // Button release
    }

    if (state == enable) {
      // Activate press when both Left and Right buttons are pressed.
      digitalWrite(GPIO_LED, HIGH);
      if (!active) {
        // new activation: record the time (once per activation)
        active = true;
        getLocalTime(time_buf, sizeof(time_buf));
        audit_log(time_buf);
        printf("Press activated at %s (audit entries: %u)\r\n", time_buf,
               (unsigned)uxQueueMessagesWaiting(audit_queue));
      }
    } else {
      digitalWrite(GPIO_LED, LOW);
      active = false;
    }
  }
}

//
// Initialization:
//
void setup() {
  int app_cpu = xPortGetCoreID();
  static int left = GPIO_BUTTONL;
  static int right = GPIO_BUTTONR;
  TaskHandle_t h;
  BaseType_t rc;

  Serial.begin(115200);
  delay(2000);  // Allow USB to connect

  // the clock must be set before the press can write timestamps
  WiFi_connect();
  SNTP_connect();

  queue = xQueueCreate(2, sizeof(int));
  assert(queue);

  // audit_queue: 200 timestamps of 64 characters each
  audit_queue = xQueueCreate(AUDIT_QUEUE_LENGTH, glob_buf_size);
  assert(audit_queue);

  pinMode(GPIO_LED, OUTPUT);
  pinMode(GPIO_BUTTONL, INPUT_PULLUP);
  pinMode(GPIO_BUTTONR, INPUT_PULLUP);

  rc = xTaskCreatePinnedToCore(debounce_task, "debounceL", 2048, &left, 1, &h, app_cpu);
  assert(rc == pdPASS);
  assert(h);

  rc = xTaskCreatePinnedToCore(debounce_task, "debounceR", 2048, &right, 1, &h, app_cpu);
  assert(rc == pdPASS);
  assert(h);

  // larger stack: this task formats timestamps (localtime_r/strftime/printf)
  rc = xTaskCreatePinnedToCore(press_task, "led", 4096, nullptr, 1, &h, app_cpu);
  assert(rc == pdPASS);
  assert(h);
}

// Not used:
void loop() {
  vTaskDelete(nullptr);
}
