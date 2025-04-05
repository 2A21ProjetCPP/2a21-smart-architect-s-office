#ifndef GCHANTIER_H
#define GCHANTIER_H

#include <QMainWindow>
#include <QFileDialog>
#include <QPixmap>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QFile>
#include <QStandardItemModel>
#include <QPdfWriter>
#include <QPainter>
#include <QPrinter>
#include <QTextDocument>
#include <QTextTable>
#include "connexion.h"
#include "chantier.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Gchantier; }
QT_END_NAMESPACE

class Gchantier : public QMainWindow
{
    Q_OBJECT

public:
    Gchantier(QWidget *parent = nullptr);
    ~Gchantier();

private slots:
    void on_addImage_clicked();
    void on_confirmButton_clicked();
    void on_leSearch_textChanged(const QString &text);

    void on_chantierTable_doubleClicked(const QModelIndex &index);

    void on_chantierTable_clicked(const QModelIndex &index);

    void on_cancelButton_clicked();

    void on_sortButton_clicked();

    void on_pdfButton_clicked();

private:
    Ui::Gchantier *ui;
    Chantier *chantier;
    QSqlTableModel *model;
    QSqlQueryModel *displayModel;
    //QSqlTableModel *todoModel when db is ready;
    QStandardItemModel *todoModel;
    QString blueprintPath;
    Connection *connection;
    bool isUpdateMode;
    int updateId;
};

#endif // GCHANTIER_H
