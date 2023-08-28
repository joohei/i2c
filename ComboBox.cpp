#include "ComboBox.h"

ComboBox::ComboBox(QWidget *parent) : QComboBox(parent)
{
  for (auto &entry : fs::directory_iterator("/dev")) {
    if (entry.path().string().find("i2c-") == std::string::npos) {
      continue;
    }

    try {
      auto *device = new Device(entry.path().c_str(), 0x37);
      device->Get(0x10);
      devices.push_back(device);
      addItem(QString::fromStdString(device->path));
    }
    catch (const std::exception &e) {
      continue;
    }
  }

  slider = new Slider(this, 0, 100, 1, parent);

  QObject::connect(this, QOverload<int>::of(&QComboBox::currentIndexChanged),
                   this, &ComboBox::OnIndexChanged);
}

void ComboBox::OnIndexChanged(int index)
{
  slider->device = devices[index];
  slider->setValue(slider->device->Get(0x10));
}
