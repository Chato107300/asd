#include "logindialog.h"
#include <QMessageBox>
#include <QCryptographicHash>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent), db(new Database()) {
    setWindowTitle("Neuro-Sys Login");
    setFixedSize(300, 200);

    titleLabel = new QLabel("Neuro-Sys", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: blue;");

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("Username");

    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Password");
    passwordEdit->setEchoMode(QLineEdit::Password);

    loginButton = new QPushButton("Login", this);
    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addWidget(usernameEdit);
    layout->addWidget(passwordEdit);
    layout->addWidget(loginButton);

    if (!db->open() || !db->createTables()) {
        QMessageBox::critical(this, "Error", "Failed to initialize database.");
    }
}

LoginDialog::~LoginDialog() {
    delete db;
}

void LoginDialog::onLoginClicked() {
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();
    QString hash = QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());

    if (db->authenticateUser(username, hash)) {
        emit loginSuccessful();
        accept();
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid username or password.");
    }
}