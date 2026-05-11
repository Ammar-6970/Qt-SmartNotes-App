#include "mainwindow.h"

#include <QApplication>

#include <QFile>

#include <QJsonDocument>

#include <QJsonObject>

#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QCoreApplication::exec();
}
