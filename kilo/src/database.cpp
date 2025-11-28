#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>
#include <QDebug>

Database::Database() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("neuro_sys.db");
}

Database::~Database() {
    close();
}

bool Database::open() {
    if (!db.open()) {
        qDebug() << "Error opening database:" << db.lastError().text();
        return false;
    }
    return true;
}

void Database::close() {
    db.close();
}

bool Database::createTables() {
    QSqlQuery query;
    if (!query.exec("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE, password_hash TEXT)")) {
        qDebug() << "Error creating table:" << query.lastError().text();
        return false;
    }
    // Add default user: admin / admin
    QString hash = QString(QCryptographicHash::hash("admin", QCryptographicHash::Sha256).toHex());
    if (!addUser("admin", hash)) {
        qDebug() << "Error adding default user";
    }
    return true;
}

bool Database::addUser(const QString& username, const QString& passwordHash) {
    QSqlQuery query;
    query.prepare("INSERT INTO users (username, password_hash) VALUES (?, ?)");
    query.addBindValue(username);
    query.addBindValue(passwordHash);
    if (!query.exec()) {
        qDebug() << "Error adding user:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::authenticateUser(const QString& username, const QString& passwordHash) {
    QSqlQuery query;
    query.prepare("SELECT password_hash FROM users WHERE username = ?");
    query.addBindValue(username);
    if (!query.exec() || !query.next()) {
        return false;
    }
    QString storedHash = query.value(0).toString();
    return storedHash == passwordHash;
}