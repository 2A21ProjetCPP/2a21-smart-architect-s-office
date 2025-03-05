#include "employee.h"
#include <QSqlError>



Employee::Employee(QString id, QString nom, QString prenom, QString email, QString poste, QString salaire, QString mdp, QString tel, QByteArray image) {
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->poste = poste;
    this->salaire = salaire;
    this->mdp = mdp;
    this->tel = tel;
    this->image = image;
}

bool Employee::ajouter() {
    QSqlQuery query;

    query.prepare("INSERT INTO employee (id, nom, prenom, email, poste, salaire, mdp, tel, image) "
                  "VALUES (:id, :nom, :prenom, :email, :poste, :salaire, :mdp, :tel, :image)");

    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":poste", poste);
    query.bindValue(":salaire", salaire);
    query.bindValue(":mdp", mdp);
    query.bindValue(":tel", tel);
    query.bindValue(":image", image);

    return query.exec();


}

// QSqlQueryModel * Employee::afficher(){
//     QSqlQueryModel * model=new QSqlQueryModel();
//     model->setQuery("select id,nom,prenom,email,poste,tel,salaire from employee");
//     return model;
// }


QSqlTableModel* Employee::afficher() {
    QSqlTableModel* model = new QSqlTableModel();
    model->setTable("EMPLOYEE");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    model->select();


    return model;
}


QSqlTableModel* Employee::sort(bool ascending) {
    QSqlTableModel* model = new QSqlTableModel();
    model->setTable("EMPLOYEE");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    Qt::SortOrder order = ascending ? Qt::AscendingOrder : Qt::DescendingOrder;
    model->setSort(model->fieldIndex("poste"), order);
    model->select();
    return model;
}



bool Employee::supprimer(QString id) {
    QSqlQuery query;
    query.prepare("DELETE FROM employee WHERE ID = :id");
    query.bindValue(":id", id);
    query.exec();

    return true;
}







