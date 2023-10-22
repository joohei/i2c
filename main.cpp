#include <QApplication>
#include <QVBoxLayout>
#include <QWidget>

#include "Slider.h"

int main(int args, char* argsv[])
{
  QApplication app(args, argsv);

  QWidget window;
  QVBoxLayout layout(&window);

  Device device(0);
  auto *slider = new Slider(&device, 0, 100, 1);

  layout.addWidget(slider);

  window.show();

  return QApplication::exec();
}
