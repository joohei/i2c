#ifndef I2C_SLIDER_H
#define I2C_SLIDER_H

#include <QSlider>

#include "ComboBox.h"

class ComboBox;

class Slider : public QSlider {
  Q_OBJECT

public:
  Slider(ComboBox *combo, int min, int max, int step, QWidget *parent = nullptr);
  ~Slider() override = default;

  Device *device;

public slots:
  void OnValueChanged(int value) const;
};

#endif
