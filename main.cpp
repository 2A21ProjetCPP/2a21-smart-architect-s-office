#include "gemployee.h"
#include <QApplication>
#include <QMessageBox>
#include "connection.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Connection c;

    c.createconnect();
    Gemployee w;
    //login w;
    w.show();
    w.showMaximized();
    w.setWindowTitle("Maquette+");
    w.setWindowIcon(QIcon(":/icons/Assets/logo.png"));
    return a.exec();
}
