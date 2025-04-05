#include "connexion.h"
#include <QDebug>

Connection::Connection()
{

}

bool Connection::createconnect()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("OracleDB");
    db.setPort(1521);
    db.setUserName("projetarchi");
    db.setPassword("123456");

    if (db.open()) {
        qDebug() << "Connected successfully!";
        return true;
    } else {
        qDebug() << "Failed to connect: " << db.lastError().text();
        return false;
    }

}
