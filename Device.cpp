#include "Device.h"

Device::Device(uint16_t index) : index(index)
{
  GetMonitorHandle();
}

Device::~Device()
{
  CloseHandle(hMonitor);
}

void Device::GetMonitorHandle()
{
  DISPLAY_DEVICE dd;
  dd.cb = sizeof(dd);

  if (!EnumDisplayDevices(nullptr, index, &dd, 0)) {
    throw std::runtime_error("Failed to enumerate display devices.");
  }

  hMonitor = CreateFile(dd.DeviceID, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                        OPEN_EXISTING, 0, nullptr);

  if (hMonitor == INVALID_HANDLE_VALUE) {
    throw std::runtime_error("Failed to open the monitor device.");
  }
}

int Device::Get(uint8_t reg)
{
  uint8_t buf[5];
  buf[0] = VCP_COMMAND;
  buf[1] = VCP_READ;
  buf[2] = 0x01;
  buf[3] = reg;
  buf[4] = CalculateChecksum(buf, 4);
  SetVCP(buf, 5);

  Sleep(40);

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

  Sleep(50);
}

void Device::SetVCP(const uint8_t *buf, size_t size) const
{
  if (!DeviceIoControl(hMonitor, 0x2a, &buf, size, nullptr, 0, nullptr,
                       nullptr)) {
    throw std::runtime_error("Failed to set VCP.");
  }
}

void Device::GetVCP(uint8_t *response, size_t size) const
{
  if (!DeviceIoControl(hMonitor, 0x2b, nullptr, 0, response, size, nullptr,
                       nullptr)) {
    throw std::runtime_error("Failed to get VCP.");
  }
}

uint8_t Device::CalculateChecksum(const uint8_t *buf, size_t size) const
{
  uint8_t checksum = 0;
  for (size_t i = 0; i < size; i++) {
    checksum += buf[i];
  }
  return checksum;
}
