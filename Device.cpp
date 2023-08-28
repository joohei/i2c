#include "Device.h"

Device::Device(const char *path, uint16_t address)
    : path(path), address(address)
{
  fd = open(path, O_RDWR);
  if (fd == -1) {
    throw std::runtime_error(std::strerror(errno));
  }

  if (ioctl(fd, I2C_SLAVE, this->address) == -1) {
    throw std::runtime_error(std::strerror(errno));
  }
}

Device::~Device()
{
  close(fd);
}

int Device::Get(uint8_t code)
{
  uint8_t buf[5];
  buf[0] = VCP_COMMAND;
  buf[1] = VCP_READ;
  buf[2] = 0x01;
  buf[3] = code;
  buf[4] = CalculateChecksum(buf, 4);
  SetVCP(buf, 5);

  /* Interval: The host should wait at least 40ms in order to enable
   * the decoding and preparation of the reply message by the display */
  usleep(40000);

  uint8_t response[12];
  GetVCP(response, 12);

  return (response[8] << 8) | response[9];
}

void Device::Set(uint8_t reg, int value)
{
  uint8_t buf[7];
  buf[0] = VCP_COMMAND;
  buf[1] = VCP_WRITE;
  buf[2] = 0x03;
  buf[3] = reg;
  buf[4] = value >> 8;
  buf[5] = value;
  buf[6] = CalculateChecksum(buf, 6);
  SetVCP(buf, 7);

  /* Interval : The host should wait at least 50ms
   * to ensure next message is received by the display. */
  usleep(50000);
}

void Device::SetVCP(const uint8_t *buf, size_t size) const
{
  if (write(fd, buf, size) != size) {
    throw std::runtime_error(std::strerror(errno));
  }
}

void Device::GetVCP(uint8_t *response, size_t size) const
{
  if (read(fd, response, size) != size) {
    throw std::runtime_error(std::strerror(errno));
  }
}

uint8_t Device::CalculateChecksum(const uint8_t *buf, size_t size) const
{
  uint8_t checksum = (address << 1);
  for (size_t i = 0; i < size; i++) {
    checksum ^= buf[i];
  }
  return checksum;
}
