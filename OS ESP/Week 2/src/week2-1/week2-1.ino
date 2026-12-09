// week2-1.ino - WiFi + NTP: set the ESP32 real time clock and print the time.
// Builds on week1-3.ino (WiFi). SNTP code based on the ESP weektaak 2 assignment.
#include <WiFi.h>
#include "week2-1.h"

// add header file for SNTP client
#include "esp_sntp.h"

// constants for SNTP client
const char* ntpServer = "nl.pool.ntp.org";

// global variables for timestamp
const int glob_buf_size = (64 * sizeof(char));
char *glob_time_buf;

// Connect to WiFi using the credentials from week2-1.h
void WiFi_connect() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    printf(".");  // progress while connecting
  }
  printf(" CONNECTED\r\n");
}

// connect with NTP server
void SNTP_connect() {
  const time_t old_past = 1577836800;  // 2020-01-01T00:00:00Z
  printf("\r\nConnect to SNTP server\r\n");

  // init time protocol sync
  sntp_setoperatingmode(SNTP_OPMODE_POLL);
  sntp_setservername(0, ntpServer);
  sntp_init();
  // time zone for the Netherlands (CET/CEST with daylight saving time)
  // https://knowledgebase.progress.com/articles/Article/P129473
  setenv("TZ", "CET-1CEST-2,M3.5.0/02:00:00,M10.5.0/03:00:00", 1);
  tzset();

  bool connected = false;
  while (!connected) {
    delay(500);
    time_t now;
    // without NTP connection time() returns a date near the Unix epoch (1970)
    if (time(&now) < old_past) {
      printf(".");
    } else {
      printf(" CONNECTED\r\n");
      connected = true;
    }
  }
}

// get current time as text in time_buf
// https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/system_time.html
void getLocalTime(char *time_buf, int time_buf_size) {
  time_t now;
  struct tm timeinfo;
  time(&now);
  localtime_r(&now, &timeinfo);
  strftime(time_buf, time_buf_size, "%c", &timeinfo);  // %c = locale date and time
  return;
}

void setup() {
  Serial.begin(115200);
  WiFi_connect();
  SNTP_connect();

  // allocate heap memory to store 1 timestamp
  glob_time_buf = (char*)malloc(glob_buf_size);

  // check if memory is allocated
  assert(glob_time_buf != NULL);
}

void loop() {
  // print the current time once per second
  getLocalTime(glob_time_buf, glob_buf_size);
  printf("%s\r\n", glob_time_buf);
  delay(1000);
}
