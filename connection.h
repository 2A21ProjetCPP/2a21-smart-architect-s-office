0#ifndef CONNECTION_H
#define CONNECTION_H
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class Connection
{
public:

    QSqlDatabase dbase;
    Connection();
    bool createconnect();

};

#endif // CONNECTION_H
