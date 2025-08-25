#include <M5GFX.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <sys/time.h>
#include <time.h>
#include <Tab5Rtc.h>

static constexpr char *SSID = "TimeMachine";
static constexpr char *WIFI_PASSWORD = "TickTock";

Tab5Rtc rtc = Tab5Rtc();

void setup() {
  M5.begin();
  Serial.begin(9600);
  Wire.begin(/* SDA */ 31, /* SCL */ 32, /* freq */ 400000); // Internal I2C
  delay(1000);
  //Tab5Rtc rtc = Tab5Rtc();
  //ArtronShop_RX8130CE rtc = ArtronShop_RX8130CE();
  if (!rtc.begin())
  {
    Serial.println("Tab5Rtc init failed");
    while (1)
    {
      delay(1000);
    }
  }
  auto &display = M5.Display;
  //display.begin();
  display.fillScreen(WHITE);
  display.setTextColor(BLACK,WHITE);
  display.setTextSize(5);
  display.setCursor(0, 0);
  display.println("Time Machine");

  setenv("TZ", "GMT0BST,M3.5.0/1,M10.5.0/2", 1);
  tzset();

  WiFi.setSleep(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(SSID, WIFI_PASSWORD, 6, false, 4);
}

void loop() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  // struct tm now{};
  // if (getLocalTime(&now))
  // {
  //   Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
  //   now.tm_year+1900, now.tm_mon+1, now.tm_mday, now.tm_hour, now.tm_min, now.tm_sec);

  //   M5.Display.setCursor(0, 40);
  //   M5.Display.printf("Time: %04d/%02d/%02d %02d:%02d:%02d     \n", now.tm_year+1900, now.tm_mon+1, now.tm_mday, now.tm_hour, now.tm_min, now.tm_sec);
  // }
  // else
  // {
  //   Serial.println("getLocalTime() Failed");
  // }

  struct tm t;
  rtc.getRtcTime(t);
  M5.Display.startWrite();
  M5.Display.setCursor(0, 80);
  M5.Display.printf("RTC Time: %04d/%02d/%02d %02d:%02d:%02d     \n", t.tm_year+1900, t.tm_mon+1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);

  M5.Display.setCursor(0, 200);
  M5.Display.printf("%d\n", tv.tv_sec);
  M5.Display.endWrite();
  delay(100);
}