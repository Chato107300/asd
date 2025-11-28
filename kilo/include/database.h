#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

class Database {
public:
    Database();
    ~Database();
    bool open();
    void close();
    bool createTables();
    bool addUser(const QString& username, const QString& passwordHash);
    bool authenticateUser(const QString& username, const QString& passwordHash);

private:
    QSqlDatabase db;
};

#endif // DATABASE_H