#ifndef CONNECTION_H
#define CONNECTION_H
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class Connection
{
public:
    Connection();
    QSqlDatabase dbase;
    bool createconnect();
};

#endif // CONNECTION_H
