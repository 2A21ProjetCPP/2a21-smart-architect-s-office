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
#include <QMainWindow>
#include <QSerialPort>
#include <QSqlDatabase>
#include "arduino.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class GRessources;
}
QT_END_NAMESPACE

class GRessources : public QMainWindow
{
    Q_OBJECT

public:
    void setupAutoComplete();
    void onTableDataChanged();
    Ressource R;
    QString apiKey;
    int selectedRow = -1;
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    explicit GRessources(QWidget *parent = nullptr);
    void checkAPIStatus();
    void handleAPIError(int statusCode, const QByteArray &response);
    void processAPIResponse(const QByteArray &response);
    ~GRessources();
    void expandRow(int row);
    Arduino arduino;
    QSqlDatabase db;

    void initializeArduino();
    bool initializeDatabase();
    void logRFIDEvent(const QString &uid);
    void updateLCD(const QString &line1, const QString &line2);
private slots:
    void on_ADDButton_clicked();
    void on_RefreshButton_clicked();
    void on_UPDATEButton_clicked();
    void on_pushButtonSort_clicked();
    void on_pushButtonSearch_clicked();
    void on_sendMessage_clicked();
    void onReadRFID();
    void onSendDataClicked();

private:
    QPlainTextEdit *chatHistory = nullptr;
    QNetworkAccessManager *networkManager;
    Ui::GRessources *ui;
    QSqlTableModel *model;
    void setupChatUI();
};

#endif // GRESSOURCES_H
