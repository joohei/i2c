#ifndef DDC_DEVICE_H
#define DDC_DEVICE_H

#include <cstdint>
#include <stdexcept>
#include <windows.h>

#define VCP_COMMAND 0x51
#define VCP_WRITE 0x84
#define VCP_READ 0x82

class Device {
public:
  Device() = default;
  Device(uint16_t index);
  ~Device();
  int Get(uint8_t reg);
  void Set(uint8_t reg, int value);

private:
  HANDLE hMonitor;
  uint16_t index;

  void GetMonitorHandle();
  void SetVCP(const uint8_t *buf, size_t size) const;
  void GetVCP(uint8_t *response, size_t size) const;
  uint8_t CalculateChecksum(const uint8_t *buf, size_t size) const;
};

#endif
