#include <M5GFX.h>
#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <sys/time.h>
#include <time.h>
#include <Tab5Rtc.h>

static constexpr char *SSID = "TimeMachine";
static constexpr char *WIFI_PASSWORD = "TickTock";
static   WebServer server(80);

static Tab5Rtc rtc = Tab5Rtc();

void setup() {
  M5.begin();
  Serial.begin(9600);
  // Set the IP address to 192.168.4.1.

  Wire.begin(/* SDA */ 31, /* SCL */ 32, /* freq */ 400000); // Internal I2C
  delay(1000);

  if (!rtc.begin())
  {
    Serial.println("Tab5Rtc init failed");
    while (1)
    {
      delay(1000);
    }
  }
  auto &display = M5.Display;

  display.fillScreen(WHITE);
  display.setTextColor(BLACK,WHITE);
  display.setTextSize(5);
  display.setCursor(0, 0);
  display.println("Time Machine");

  IPAddress local_ip(192, 168, 4, 1);
  IPAddress gateway(192, 168, 4, 1);
  IPAddress subnet(255, 255, 255, 0);
  WiFi.softAPConfig(local_ip, gateway, subnet);

  WiFi.setSleep(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(SSID, WIFI_PASSWORD, 6, false, 4);

  // Setup a web server
  server.on("/", [&]() {
    struct tm t;
    rtc.getRtcTime(t);
    char buf[128];
    snprintf(buf, sizeof(buf),
             "<html><head><title>Time Machine</title></head><body><h1>Time Machine</h1>"
             "<p>Date: %04d/%02d/%02d<br>"
             "Time: %02d:%02d:%02d</p>"
             "</body></html>",
             t.tm_year + 1900, t.tm_mon + 1, t.tm_mday,
             t.tm_hour, t.tm_min, t.tm_sec);
    server.send(200, "text/html", buf);
  });
  server.begin();

  // Print IP address
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
}

void loop()
{
  server.handleClient();
  struct tm t;
  rtc.getRtcTime(t);
  M5.Display.startWrite();
  M5.Display.setCursor(0, 80);
  M5.Display.printf("Date: %04d/%02d/%02d    \nTime: %02d:%02d:%02d     \n", t.tm_year+1900, t.tm_mon+1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
  M5.Display.endWrite();
  delay(100);
}