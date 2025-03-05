#include "gchantier.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Gchantier w;
    w.setWindowTitle("Maquette +");
    w.show();
    return a.exec();
}
