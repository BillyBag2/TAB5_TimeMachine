#include <Arduino.h>
#include <ArtronShop_RX8130CE.h>

class Tab5Rtc {
public:
  Tab5Rtc():RX8130CE()
  {

  }

  bool begin() 
  {
    if(!RX8130CE.begin())
    {
      Serial.println("RX8130CE.begin() Failed ");
      return false;
    }
    return true;
  }

  bool getRtcTime(struct tm& t)
  {
    bool ret = false;
    if(RX8130CE.getTime(&t))
    {
      time_t seconds = mktime(&t);
      struct timeval now = { .tv_sec = seconds, .tv_usec = 0 };
      int result = settimeofday(&now, nullptr);
      Serial.printf("%d\n", result);
      ret = true;
    }
    return ret;
  }
private:
  ArtronShop_RX8130CE RX8130CE;  // RX8130 on I2C (addr 0x32)
};