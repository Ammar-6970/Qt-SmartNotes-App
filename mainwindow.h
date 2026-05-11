#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "NoteManager.h"

#include <QMainWindow>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    int noteCounter = 0;

    NoteManager noteManager;

};
#endif // MAINWINDOW_H
