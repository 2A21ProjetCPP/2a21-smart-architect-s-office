#include "chantier.h"

Chantier::Chantier(QSqlTableModel *model, QObject *parent)
    : QObject(parent), model(model)
{
}

Chantier::~Chantier()
{
}

void Chantier::create(const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData)
{
    QSqlQuery query(model->database());
    query.prepare("INSERT INTO PROJETARCHI.CHANTIERS (ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT) "
                  "VALUES (chantier_seq.NEXTVAL, :name, :localisation, :description, :priority, :blueprint)");
    query.bindValue(":id", id);
    query.bindValue(":name", name.trimmed());
    query.bindValue(":localisation", localisation.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":priority", priority);
    query.bindValue(":blueprint", blueprintData, QSql::In | QSql::Binary);

    if (!query.exec()) {
        qDebug() << "failed to insert data: " << query.lastError().text();
    } else {
        model->select();
    }
}

void Chantier::displayTable()
{
    model->setFilter("");
    model->select();
}

void Chantier::search(const QString &text)
{
    if (text.isEmpty()) {
        model->setFilter("");
    } else {
        QString filter = QString("UPPER(ID) LIKE '%%1%' OR UPPER(NAME) LIKE '%%1%' OR UPPER(LOCALISATION) LIKE '%%1%' OR "
                                 "UPPER(DESCRIPTION) LIKE '%%1%' OR UPPER(PRIORITY) LIKE '%%1%'").arg(text.toUpper());
        model->setFilter(filter);
    }
    model->select();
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
        qDebug() << "Failed to update row: " << query.lastError().text();
    } else {
        model->select();
    }
}
