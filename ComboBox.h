#ifndef I2C_COMBOBOX_H
#define I2C_COMBOBOX_H

#include <QComboBox>

#include <filesystem>

#include "Device.h"
#include "Slider.h"

namespace fs = std::filesystem;

class Slider;

class ComboBox : public QComboBox {
  Q_OBJECT

public:
  ComboBox(QWidget *parent = nullptr);
  ~ComboBox() override = default;

  std::vector<Device *> devices;
  Slider *slider;

public slots:
  void OnIndexChanged(int value);
};

#endif
