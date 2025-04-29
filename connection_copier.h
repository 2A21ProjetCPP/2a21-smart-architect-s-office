#ifndef CONNECTION_COPIER_H
#define CONNECTION_COPIER_H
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

#endif // CONNECTION_COPIER_H
