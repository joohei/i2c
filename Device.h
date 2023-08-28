#ifndef I2C_DEVICE_H
#define I2C_DEVICE_H

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <memory>
#include <stdexcept>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_SLAVE 0x0703

#define VCP_COMMAND 0x51
#define VCP_WRITE 0x84
#define VCP_READ 0x82

class Device {

public:
  Device() = default;
  Device(const char *path, uint16_t address);
  ~Device();
  int Get(uint8_t code);
  void Set(uint8_t code, int value);

  std::string path;

private:
  int fd;
  uint16_t address;

  void SetVCP(const uint8_t *buf, size_t size) const;
  void GetVCP(uint8_t *response, size_t size) const;
  uint8_t CalculateChecksum(const uint8_t *buf, size_t size) const;
};

#endif
