#include <Arduino.h>
#include <ArtronShop_RX8130CE.h>

class Tab5Rtc {
public:
  Tab5Rtc():RX8130CE()
  {

  }

  bool begin() 
  {
    return RX8130CE.begin();
  }

  bool getRtcTime(struct tm& t)
  {
    return RX8130CE.getTime(&t);
  }
private:
  ArtronShop_RX8130CE RX8130CE;  // RX8130 on I2C (addr 0x32)
};