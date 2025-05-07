#ifndef GEMPLOYEE_H
#define GEMPLOYEE_H

#include "fournisseurs.h"
#include "ressources.h"
#include "arduino.h"
#include "employee.h"
#include "chantier.h"
#include "clients.h"
#include "smssender.h"
#include "projet.h"

//  UI
#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QDate>
#include <QCompleter>
#include <QStringList>
#include <QMovie>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QPixmap>
#include <QFileDialog>
#include <QProcess>
#include <QTimer>
#include <QDebug>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QRegularExpression>

// SQL
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QSortFilterProxyModel>

// network
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

// audio
#include <QAudioSource>
#include <QAudioDevice>
#include <QMediaDevices>
#include <QBuffer>
#include <QTextToSpeech>

// arduino
#include <QSerialPort>
#include <QSerialPortInfo>

// 3D
#include <Qt3DCore/QEntity>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QPointLight>
#include <Qt3DRender/QMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QOrbitCameraController>

#include <curl/curl.h>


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
    void handleArduinoInput(const QString &input);
    void on_resourcesButton_clicked();

    void on_ADDButton_clicked();
    void on_RefreshButton_clicked();
    void on_UPDATEButton_clicked();
    void on_pushButtonSort_clicked();
    void on_pushButtonSearch_clicked();
    void on_sendMessage_clicked();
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

    void on_push_Button_add_7_clicked();

    void on_push_Button_add_8_clicked();

    //void on_searchAndDisplayOnLCDButton_2_clicked();

    void verifierEtAfficherRessourcesEpuisees();

    void on_pushButton_verifRessources_clicked();
    void checkArduinoData();
    void showAccessGranted();
    void showAccessDenied();

    void generatepdf();
    void on_add_clicked();
    void on_ref_clicked();
    void on_up_clicked();
    void trierParId();
    void rechercherProjet();
    void afficherStatistiques();
    void envoyerParEmail();
    // Audio and Speech processing slots
    void on_voice_clicked();
    void processAudioBuffer();
    //void readData();
    void onRowDoubleClicked2(const QModelIndex &index);
    void onTableRowSelected1(int row, int column);


private:
    Ui::Gemployee *ui;
    QByteArray imageData;
    Employee em;
    Chantier *chantier;
    QSqlTableModel *model;
    QSqlTableModel *chantiermodel;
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
    Projet P;
    QSqlTableModel *projectModel;

    // Private Members
    QAudioSource* audioInput = nullptr;  // Updated to QAudioSource
    QBuffer* audioBuffer = nullptr;
    QTextToSpeech* speech = nullptr;  // Initialized in constructor

    // Methods for audio recording and speech recognition
    void startRecording();
    void stopRecording();
    QString recognizeSpeech(const QByteArray &audioData);

    // Widgets UI
    QLabel *labelTemperature;
    QLabel *labelHumidity;
    QLabel *labelStatus;

    // Méthodes d'initialisation
    void setupUI();
    void setupArduino();

    // Méthodes de traitement
    void processLine(const QByteArray &line);
    void updateUI(float temperature, float humidity);
    void showError(const QString &message);

public slots:
    void onRowDoubleClicked(const QModelIndex &index);
    void search(const QString &text);
    void showUi(bool show);
    //void onReadRFID();

};
#endif // GEMPLOYEE_H
