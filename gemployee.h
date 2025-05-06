#ifndef GEMPLOYEE_H
#define GEMPLOYEE_H

#include "fournisseurs.h"
#include "ressources.h"
#include "arduino.h"
#include "employee.h"
#include "chantier.h"
#include "clients.h"
#include "smssender.h"
#include <QMainWindow>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QVBoxLayout>
#include <QSerialPort>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QSortFilterProxyModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QPixmap>
#include <QBuffer>
#include <QFileDialog>
#include <QProcess>
#include <QTimer>
#include <QDebug>
#include <QPropertyAnimation>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QGraphicsOpacityEffect>
#include <QCompleter>
#include <QStringList>
#include <QMovie>
#include <QDate>
#include <QRegularExpression>

#include <Qt3DCore/QEntity>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QPointLight>
#include <Qt3DRender/QMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include<Qt3DExtras/QOrbitCameraController>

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
    void setupAutoComplete();
    void onTableDataChanged();
    Ressource R;
    QString apiKey;
    int selectedRow = -1;
    void onRowDoubleClicked1(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    void checkAPIStatus();
    void handleAPIError(int statusCode, const QByteArray &response);
    void processAPIResponse(const QByteArray &response);
    void expandRow(int row);
    Arduino arduino;
    QSqlDatabase db;

    void initializeArduino();
    bool initializeDatabase();
    void logRFIDEvent(const QString &uid);
    void updateLCD(const QString &line1, const QString &line2);
    int id;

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

    void on_addImage_clicked();
    void on_confirmButton_5_clicked();
    void on_leSearch_2_textChanged(const QString &text);
    void on_chantierTable_doubleClicked(const QModelIndex &index);
    void on_chantierTable_clicked(const QModelIndex &index);
    void on_cancelButton_clicked();
    void on_sortButton_2_clicked();
    void on_pdfButton_2_clicked();
    void on_AddTask_clicked();
    void on_ConfirmTask_clicked();
    void on_todoTable_doubleClicked(const QModelIndex &index);
    void on_addPromptImage_clicked();
    void on_goPage1_clicked();
    void on_goPage2_clicked();
    void on_GenerateButton_clicked();
    void on_goToEmployee_clicked();
    void on_clientsButton_clicked();
    void on_constructionSiteButton_clicked();

    void on_resourcesButton_clicked();

    void on_ADDButton_clicked();
    void on_RefreshButton_clicked();
    void on_UPDATEButton_clicked();
    void on_pushButtonSort_clicked();
    void on_pushButtonSearch_clicked();
    void on_sendMessage_clicked();
    void onReadRFID();
    void onSendDataClicked();

    void on_ajouter_clicked();

    void on_pushbutton_update_clicked();

    void on_pushbutton_delete_clicked();

    void on_tabc_activated(const QModelIndex &index);

    void on_lineEdit_6_textChanged(const QString &arg1);

    void on_pushButton_10_clicked();

    void on_STAT_clicked();

    void on_comboBox_2_currentIndexChanged(int index);

    void on_pushButton_TRI1_2_clicked();
    void chargerListeProjets();
    void resetNavButtonStyles();
    void on_projectButton_clicked();
    void on_providersButton_clicked();

    void on_push_Button_add_5_clicked();

    void on_pushButton_c_4_clicked();

    void on_pushButton_c_3_clicked();

    void on_tabf_2_activated(const QModelIndex &index);

    void on_lineEdit_9_textChanged(const QString &arg1);

    void on_comboBox_4_currentIndexChanged(int index);

    void on_push_Button_add_6_clicked();

    //void on_push_Button_add_7_clicked();

    void on_push_Button_add_8_clicked();

    //void on_searchAndDisplayOnLCDButton_2_clicked();

    //void verifierEtAfficherRessourcesEpuisees();

    //void on_pushButton_verifRessources_clicked();
    void checkArduinoData();
    void showAccessGranted();
    void showAccessDenied();


private:
    Ui::Gemployee *ui;
    QByteArray imageData;
    Employee em;
    Chantier *chantier;
    QSqlTableModel *model;
    QSqlQueryModel *displayModel;
    QSqlTableModel *todoSqlModel;
    QSqlQueryModel *todoDisplayModel;
    QString blueprintPath;
    bool isUpdateMode;
    int updateId;
    int selectedChantierId;
    bool isTaskUpdateMode;
    int taskUpdateId;
    QString promptImagePath;
    Qt3DExtras::Qt3DWindow *view;
    QWidget *container;
    Qt3DCore::QEntity *rootEntity;
    Qt3DRender::QMesh *mesh;
    QPlainTextEdit *chatHistory = nullptr;
    QNetworkAccessManager *networkManager;
    QSqlTableModel *modell;
    void setupChatUI();
    Clients c;
    SmsSender sender;
    QByteArray data;
    Fournisseurs f;

public slots:
    void onRowDoubleClicked(const QModelIndex &index);
    void search(const QString &text);
    void showUi(bool show);

};
#endif // GEMPLOYEE_H
