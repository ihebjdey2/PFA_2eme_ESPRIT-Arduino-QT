#include "connection.h"
#include <QSettings>

Connection::Connection()
{
}

bool Connection::createconnect()
{
    db = QSqlDatabase::addDatabase("QODBC");
    QSettings settings("config.ini", QSettings::IniFormat);
    db.setDatabaseName(settings.value("Database/name", "Driver={Oracle in XE};Dbq=//localhost:1521/XE;").toString());
    db.setUserName(settings.value("Database/username").toString());
    db.setPassword(settings.value("Database/password").toString());
    return db.open();
}

void Connection::closeConnection()
{
    db.close();
}
