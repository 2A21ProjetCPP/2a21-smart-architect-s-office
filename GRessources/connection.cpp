#include "connection.h"

Connection::Connection()
{

}

bool Connection::createconnect()
{bool test=false;
     dbase = QSqlDatabase::addDatabase("QODBC");
    dbase.setDatabaseName("projetarchi");//inserer le nom de la source de données
    dbase.setUserName("projetarchi");//inserer nom de l'utilisateur
    dbase.setPassword("123456");//inserer mot de passe de cet utilisateur

    if (dbase.open())
        test=true;





    return  test;
}
