#pragma once
#include <cstdint>

class SoftwareSerial {
public:
  SoftwareSerial(uint8_t rx, uint8_t tx);
  void begin(uint32_t baud);
  int available();
  bool overflow();
  int read();
  void write(uint8_t value);
};
