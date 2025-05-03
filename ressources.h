#ifndef RESSOURCE_H
#define RESSOURCE_H
#include <string>
#include<QString>
#include <ui_gressources.h>
#include<QSql>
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
    void ajout(Ui::GRessources *ui);
    void afficher(Ui::GRessources *ui);
    void tri(Ui::GRessources *ui);
    void search(Ui::GRessources *ui);
    void generatePDF(Ui::GRessources *ui);
    void generateStatistics(Ui::GRessources *ui);
    bool update(QString newPrice, QString newQuantity, QString newType, QString id, QString newIDFournisseur);
private:
    int ID;
    int Quantity;
    std::string Type;
    int Prix;
};

#endif // RESSOURCE_H
