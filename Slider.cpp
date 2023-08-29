#include "Slider.h"

Slider::Slider(Device *device, int min, int max, int step, QWidget *parent)
    : QSlider(Qt::Horizontal, parent), device(device)
{
  setRange(min, max);
  setSingleStep(step);
  setValue(device->Get(0x10));
  QObject::connect(this, &QSlider::valueChanged, this, &Slider::OnValueChanged);
}

void Slider::OnValueChanged(int value) const
{
  device->Set(0x10, value);
}
