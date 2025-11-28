#include <QApplication>
#include "logindialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    LoginDialog loginDialog;
    MainWindow mainWindow;

    QObject::connect(&loginDialog, &LoginDialog::loginSuccessful, [&]() {
        loginDialog.hide();
        mainWindow.show();
    });

    loginDialog.show();

    return app.exec();
}