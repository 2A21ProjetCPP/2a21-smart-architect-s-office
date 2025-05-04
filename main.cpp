#include "gchantier.h"
#include "connexion.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Connection con;
    con.createconnect();
    Gchantier w;
    w.setWindowTitle("Maquette +");
    w.show();
    return a.exec();
}
