#ifndef GRESSOURCES_H
#define GRESSOURCES_H

#include <QMainWindow>
#include"ressources.h"
#include <QSqlTableModel>
QT_BEGIN_NAMESPACE
namespace Ui {
class GRessources;
}
QT_END_NAMESPACE

class GRessources : public QMainWindow
{
    Q_OBJECT

public:
    Ressource R;
    int selectedRow=-1;
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    GRessources(QWidget *parent = nullptr);
    Ui::GRessources *ui;
    QSqlTableModel *model;
    ~GRessources();

private slots:


    void on_ADDButton_clicked();

    void on_RefreshButton_clicked();

    void on_UPDATEButton_clicked();

    void on_pushButtonSort_clicked();

    void on_pushButtonSearch_clicked();

private:

};
#endif // GRESSOURCES_H
