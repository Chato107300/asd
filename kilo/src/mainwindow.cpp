#include "mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), spoofer(new Spoofer()) {
    setWindowTitle("Neuro-Sys - Fivem Spoofer");
    setFixedSize(600, 400);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    // Left panel
    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    titleLabel = new QLabel("Fivem Spoofer", leftPanel);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    leftLayout->addWidget(titleLabel);
    mainLayout->addWidget(leftPanel, 1);

    // Right panel
    QWidget* rightPanel = new QWidget();
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    unlinkButton = new QPushButton("Unlink Rockstar Account", rightPanel);
    removeBansButton = new QPushButton("Remove Bans", rightPanel);
    hardwareSpoofButton = new QPushButton("Hardware ID Spoofing", rightPanel);
    injectButton = new QPushButton("Inject", rightPanel);

    connect(unlinkButton, &QPushButton::clicked, this, &MainWindow::onUnlinkRockstarClicked);
    connect(removeBansButton, &QPushButton::clicked, this, &MainWindow::onRemoveBansClicked);
    connect(hardwareSpoofButton, &QPushButton::clicked, this, &MainWindow::onHardwareSpoofClicked);
    connect(injectButton, &QPushButton::clicked, this, &MainWindow::onInjectClicked);

    rightLayout->addWidget(unlinkButton);
    rightLayout->addWidget(removeBansButton);
    rightLayout->addWidget(hardwareSpoofButton);
    rightLayout->addWidget(injectButton);
    rightLayout->addStretch();
    mainLayout->addWidget(rightPanel, 1);
}

MainWindow::~MainWindow() {
    delete spoofer;
}

void MainWindow::onUnlinkRockstarClicked() {
    if (spoofer->unlinkRockstarAccount()) {
        QMessageBox::information(this, "Success", "Rockstar account unlinked successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to unlink Rockstar account.");
    }
}

void MainWindow::onRemoveBansClicked() {
    if (spoofer->removeBans()) {
        QMessageBox::information(this, "Success", "Bans removed successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to remove bans.");
    }
}

void MainWindow::onHardwareSpoofClicked() {
    if (spoofer->spoofHardwareID()) {
        QMessageBox::information(this, "Success", "Hardware ID spoofed successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to spoof hardware ID.");
    }
}

void MainWindow::onInjectClicked() {
    if (spoofer->injectScript()) {
        QMessageBox::information(this, "Success", "Script injected successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Failed to inject script.");
    }
}