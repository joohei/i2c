#include <QApplication>
#include <QVBoxLayout>
#include <QWidget>

#include "Slider.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);

  QWidget window;
  QVBoxLayout layout(&window);

  Device device("/dev/i2c-7", 0x37);
  auto *slider = new Slider(&device, 0, 100, 1);

  layout.addWidget(slider);

  window.show();

  return QApplication::exec();
}
