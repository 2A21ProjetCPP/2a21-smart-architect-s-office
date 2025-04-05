#include "chantier.h"

Chantier::Chantier(QSqlTableModel *model, QSqlQueryModel *displayModel, QObject *parent)
    : QObject(parent), model(model), displayModel(displayModel)
{
}

Chantier::~Chantier()
{
}

void Chantier::create(const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData, const int &idprojet)
{
    QSqlQuery query(model->database());
    query.prepare("INSERT INTO PROJETARCHI.CHANTIERS (ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET) "
                  "VALUES (chantier_seq.NEXTVAL, :name, :localisation, :description, :priority, :blueprint, :idprojet)");
    query.bindValue(":id", id);
    query.bindValue(":name", name.trimmed());
    query.bindValue(":localisation", localisation.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":priority", priority);
    query.bindValue(":blueprint", blueprintData, QSql::In | QSql::Binary);
    //controle de saisie
    query.bindValue(":idprojet", idprojet);

    if (!query.exec()) {
        qDebug() << "failed to insert data: " << query.lastError().text();
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::displayTable()
{
    displayModel->setQuery("SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT,IDPROJET FROM PROJETARCHI.CHANTIERS");
}


void Chantier::deleteRow(int id)
{
    QSqlQuery query(model->database());
    query.prepare("DELETE FROM PROJETARCHI.CHANTIERS WHERE ID = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "failed to delete row: " << query.lastError().text();
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::update(int id, const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData)
{
    QSqlQuery query(model->database());
    query.prepare("UPDATE PROJETARCHI.CHANTIERS SET NAME = :name, LOCALISATION = :localisation, "
                  "DESCRIPTION = :description, PRIORITY = :priority, BLUEPRINT = :blueprint WHERE ID = :id");
    query.bindValue(":id", id);
    query.bindValue(":name", name.trimmed());
    query.bindValue(":localisation", localisation.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":priority", priority);
    query.bindValue(":blueprint", blueprintData, QSql::In | QSql::Binary);

    if (!query.exec()) {
        qDebug() << "failed to update row: " << query.lastError().text();
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::search(const QString &text)
{
    if (text.isEmpty()) {
        displayModel->setQuery("SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET FROM PROJETARCHI.CHANTIERS");
    } else {
        QString queryString = QString(
                                  "SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT FROM PROJETARCHI.CHANTIERS "
                                  "WHERE UPPER(ID) LIKE '%%1%' OR UPPER(NAME) LIKE '%%1%' OR UPPER(LOCALISATION) LIKE '%%1%' OR "
                                  "UPPER(DESCRIPTION) LIKE '%%1%' OR UPPER(PRIORITY) LIKE '%%1%'").arg(text.toUpper());
        displayModel->setQuery(queryString);
    }
}

void Chantier::sortByPriority(Qt::SortOrder order)
{
    QString sortDirection = (order == Qt::AscendingOrder) ? "ASC" : "DESC";
    QString orderCondition = QString(
                                 "ORDER BY CASE UPPER(PRIORITY) "
                                 "WHEN 'LOW' THEN 1 "
                                 "WHEN 'MEDIUM' THEN 2 "
                                 "WHEN 'HIGH' THEN 3 "
                                 "ELSE 0 END %1").arg(sortDirection);

    QString queryString = "SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET FROM PROJETARCHI.CHANTIERS " + orderCondition;

    displayModel->setQuery(queryString);

    QSqlQuery query(model->database());
    query.prepare(queryString);
    if (!query.exec()) {
        qDebug() << "failed to sort by priority:" << query.lastError().text();
    }
}
