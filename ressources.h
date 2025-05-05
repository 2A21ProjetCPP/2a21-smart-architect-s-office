#ifndef RESSOURCE_H
#define RESSOURCE_H
#include <string>
#include<QString>
#include<QSql>
#include "ui_gemployee.h"

class Ressource
{
public:
    Ressource(){};
    int selectedRow=-1;
    int getID();
    int getQuantity();
    int getPrix();
    std::string getType();
    void setID(int x);
    void setQuantity(int x);
    void setPrix(int x);
    void setType(std::string x);
    bool supprimer(QString ID);
    void ajout(Ui::Gemployee *ui);
    void afficher(Ui::Gemployee *ui);
    void tri(Ui::Gemployee *ui);
    void search(Ui::Gemployee *ui);
    void generatePDF(Ui::Gemployee *ui);
    void generateStatistics(Ui::Gemployee *ui);
    bool update(QString newPrice, QString newQuantity, QString newType, QString id, QString newIDFournisseur);
private:
    int ID;
    int Quantity;
    std::string Type;
    int Prix;
};

#endif // RESSOURCE_H
