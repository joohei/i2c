#include <QApplication>
#include <QVBoxLayout>
#include <QWidget>

#include "ComboBox.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);

  QWidget window;
  QVBoxLayout layout(&window);

  auto *combo = new ComboBox(&window);

  layout.addWidget(combo);
  layout.addWidget(combo->slider);

  window.show();

  return QApplication::exec();
}
