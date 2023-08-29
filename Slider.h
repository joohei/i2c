#ifndef I2C_SLIDER_H
#define I2C_SLIDER_H

#include <QSlider>

#include "Device.h"

class Slider : public QSlider {
  Q_OBJECT

public:
  Slider(Device *device, int min, int max, int step, QWidget *parent = nullptr);
  ~Slider() override = default;

  Device *device;

public slots:
  void OnValueChanged(int value) const;
};

#endif
