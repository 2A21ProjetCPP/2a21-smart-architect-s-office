#ifndef GRESSOURCES_H
#define GRESSOURCES_H

#include <QMainWindow>
#include "ressources.h"
#include <QSqlTableModel>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QVBoxLayout>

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
    int selectedRow = -1;
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    explicit GRessources(QWidget *parent = nullptr);
    ~GRessources();

private slots:
    void on_ADDButton_clicked();
    void on_RefreshButton_clicked();
    void on_UPDATEButton_clicked();
    void on_pushButtonSort_clicked();
    void on_pushButtonSearch_clicked();

private:
    Ui::GRessources *ui;
    QSqlTableModel *model;
};

#endif // GRESSOURCES_H
