#ifndef GPROJET_H
#define GPROJET_H
#include "projet.h"
#include <QMainWindow>
#include <QDate>
#include <QTableWidgetItem>
#include <QSqlTableModel>

QT_BEGIN_NAMESPACE
namespace Ui {
class GProjet;
}
QT_END_NAMESPACE

class GProjet : public QMainWindow
{
    Q_OBJECT

public:
    Projet P;
    int selectedRow=-1;
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    GProjet(QWidget *parent = nullptr);
    Ui::projet *ui;
    QSqlTableModel *model;
    ~GProjet();

private slots:
    void on_add_clicked(); // Slot for the add button
    void showStatPage();   // Slot to show the stat page
    void showMailPage();   // Slot to show the mail page

    void on_ref_clicked();

    void on_up_clicked();

    //void on_pushButtonSort_clicked();

    //void on_pushButtonSearch_clicked();
private:
    void toggleRightMenu(); // Function to toggle the right menu
    void afficherProjet(const QString &name, const QString &description); // Function to display project in the table
};

#endif // PROJET_H
