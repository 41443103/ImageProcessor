#include "mainwindow.h"

#include <QApplication>
#include <QTransform>
#include <QToolButton>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
