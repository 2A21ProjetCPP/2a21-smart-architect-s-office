#ifndef GEMPLOYEE_H
#define GEMPLOYEE_H

#include <QMainWindow>
#include "employee.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlQuery>
#include <QPixmap>
#include <QBuffer>
#include <QDebug>
#include <QSqlTableModel>
#include <QSqlError>
#include <QSortFilterProxyModel>

QT_BEGIN_NAMESPACE
namespace Ui {
class Gemployee;
}
QT_END_NAMESPACE

class Gemployee : public QMainWindow
{
    Q_OBJECT

public:
    bool ajouter(int id);
    Gemployee(QWidget *parent = nullptr);
    ~Gemployee();

private slots:
    void on_confirmButton_3_clicked();
    //void on_pushButton_clicked();

    void on_sortButton_clicked();

    void on_pdfButton_clicked();

    void on_login_clicked();

    void on_logoutButton_clicked();

    void on_statButton_clicked();


    void on_pushButton_2_clicked();

    void on_forgot_clicked();

    //void on_pushButton_3_clicked();

private:
    Ui::Gemployee *ui;
    QByteArray imageData;
    Employee em;


public slots:
    void onRowDoubleClicked(const QModelIndex &index);
    void search(const QString &text);
    void showUi(bool show);

};
#endif // GEMPLOYEE_H
