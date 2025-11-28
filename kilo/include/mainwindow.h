#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "spoofer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onUnlinkRockstarClicked();
    void onRemoveBansClicked();
    void onHardwareSpoofClicked();
    void onInjectClicked();

private:
    QLabel* titleLabel;
    QPushButton* unlinkButton;
    QPushButton* removeBansButton;
    QPushButton* hardwareSpoofButton;
    QPushButton* injectButton;
    Spoofer* spoofer;
};

#endif // MAINWINDOW_H