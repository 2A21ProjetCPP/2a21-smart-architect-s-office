#include "gemployee.h"
#include "./ui_gemployee.h"
#include "smssender.h"
#include "arduino.h"
#include "qrcode.h"

// SMTP
#include "SmtpClient-for-Qt/src/smtpclient.h"
#include "SmtpClient-for-Qt/src/mimemessage.h"
#include "SmtpClient-for-Qt/src/mimetext.h"
#include "SmtpClient-for-Qt/src/emailaddress.h"

// UI
#include <QBuffer>
#include <QDate>
#include <QDateTime>
#include <QDebug>
#include <QDesktopServices>
#include <QDialog>
#include <QFile>
#include <QFileDialog>
#include <QGraphicsDropShadowEffect>
#include <QImage>
#include <QInputDialog>
#include <QIntValidator>
#include <QLabel>
#include <QMap>
#include <QMessageBox>
#include <QPainter>
#include <QPdfWriter>
#include <QPixmap>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QStringList>
#include <QSystemTrayIcon>
#include <QTableWidgetItem>
#include <QTextToSpeech>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>
#include <QVBoxLayout>

// SQL
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlRecord>

//  charts
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>

// audio
#include <QAudioInput>
#include <QAudioSource>
#include <QMediaDevices>
#include <QAudioDevice>

// network
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSslConfiguration>
#include <QSslSocket>

// arduino
#include <QSerialPort>
#include <QSerialPortInfo>


Arduino myArduino;
// #include <opencv2/opencv.hpp>

using namespace qrcodegen;
using namespace std;

Gemployee::Gemployee(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Gemployee)
    , em("", "", "", "", "", "", "", "", imageData, "", "")
    , networkManager(new QNetworkAccessManager(this))
{

    ui->setupUi(this);

    ui->stackedWidget->setCurrentIndex(1);
    QSqlTableModel *model = em.afficher();

    ui->employeeList->setModel(model);
    ui->employeeList->hideColumn(model->fieldIndex("mdp"));
    ui->employeeList->hideColumn(model->fieldIndex("image"));
    ui->employeeList->hideColumn(model->fieldIndex("question"));
    ui->employeeList->hideColumn(model->fieldIndex("reponse"));
    ui->employeeList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->employeeList->resizeColumnsToContents();
    ui->tabf_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tabf_2->resizeColumnsToContents();

    ui->tabc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tabc->resizeColumnsToContents();
    ui->tableView_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView_2->resizeColumnsToContents();


    ui->employeeList->horizontalHeader()->setStretchLastSection(true);
    ui->employeeList->verticalHeader()->setVisible(false);

    ui->tableView_2->setModel(c.avoir());
    ui->tabc->setModel(c.afficher());

    // 🔽 Appel de la méthode pour remplir la comboBox des projets
    chargerListeProjets();

    connect(ui->pushButton_11, &QPushButton::clicked, this , &Gemployee::on_pushButton_verifRessources_clicked);


    connect(ui->employeeList, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked);
    connect(ui->leSearch, &QLineEdit::textChanged, this, &Gemployee::search);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(50);
    shadow->setOffset(0, 15);
    shadow->setColor(QColor(0, 0, 0, 40));
    ui->widget_8->setGraphicsEffect(shadow);
    setupChatUI();

    ui->emailIcon->setParent(ui->leEmail_2);
    ui->mdpIcon->setParent(ui->leMdp);
    ui->emailIcon_2->setParent(ui->leEmail_3);
    ui->cinIcon->setParent(ui->leCin_2);
    ui->telIcon->setParent(ui->leTel_2);
    int iconX = 6;
    int iconSize = 20;
    int iconY = (ui->leEmail_2->height() - iconSize) / 2;
    ui->emailIcon->move(iconX, iconY);
    ui->mdpIcon->move(iconX, iconY);
    ui->emailIcon_2->move(iconX, iconY);
    ui->cinIcon->move(iconX, iconY);
    ui->telIcon->move(iconX, iconY);

    ui->leQuestion->addItems({
        "Quelle est votre couleur préférée ?",
        "Quel est le nom de votre premier animal ?",
        "Quel est le nom de votre film préféré ?",
        "Quel est le nom de votre ville natale ?",
        "Quelle est la profession de votre père ?",
        "Quelle est votre chanson préférée ?"
    });

    view = new Qt3DExtras::Qt3DWindow();
    container = QWidget::createWindowContainer(view);
    container->show();


    rootEntity = new Qt3DCore::QEntity();

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 0, 40.0f));
    camera->setViewCenter(QVector3D(0, 0, 0));

    Qt3DExtras::QOrbitCameraController *camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    camController->setLinearSpeed( 50.0f );
    camController->setLookSpeed( 180.0f );
    camController->setCamera(camera);

    Qt3DCore::QEntity *lightEntity = new Qt3DCore::QEntity(rootEntity);
    Qt3DRender::QPointLight *light = new Qt3DRender::QPointLight(lightEntity);
    light->setColor(Qt::white);
    light->setIntensity(1.0f);
    Qt3DCore::QTransform *lightTransform = new Qt3DCore::QTransform(lightEntity);
    lightTransform->setTranslation(QVector3D(0, 0, 40.0f));
    lightEntity->addComponent(light);
    lightEntity->addComponent(lightTransform);

    mesh = new Qt3DRender::QMesh();
    Qt3DCore::QEntity *meshEntity = new Qt3DCore::QEntity(rootEntity);
    meshEntity->addComponent(mesh);
    Qt3DExtras::QPhongMaterial *material = new Qt3DExtras::QPhongMaterial(meshEntity);
    material->setDiffuse(Qt::white);
    meshEntity->addComponent(material);

    view->setRootEntity(rootEntity);

    chantiermodel = new QSqlTableModel(this);
    chantiermodel->setTable("PROJETARCHI.CHANTIERS");
    chantiermodel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    chantiermodel->select();

    displayModel = new QSqlQueryModel(this);

    todoSqlModel = new QSqlTableModel(this);
    todoSqlModel->setTable("INTERVENIR");
    todoSqlModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    todoSqlModel->select();

    todoDisplayModel = new QSqlQueryModel(this);

    chantier = new Chantier(chantiermodel, displayModel, todoSqlModel, todoDisplayModel, this);

    chantier->displayTable();
    ui->chantierTable->setModel(displayModel);
    ui->chantierTable->horizontalHeader()->setStretchLastSection(true);
    ui->chantierTable->verticalHeader()->setVisible(false);
    //ui->chantierTable->setSortingEnabled(true);
    ui->chantierTable->horizontalHeader()->setSectionsClickable(true);
    ui->chantierTable->horizontalHeader()->setSortIndicatorShown(true);
    ui->chantierTable->setItemDelegateForColumn(5, new Chantier::ImageDelegate(ui->chantierTable));
    ui->chantierTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    ui->chantierTable->horizontalHeader()->setMinimumSectionSize(300);
    ui->chantierTable->verticalHeader()->setDefaultSectionSize(200);

    chantier->displayTasks();
    ui->todoTable->setModel(todoDisplayModel);
    ui->todoTable->horizontalHeader()->setStretchLastSection(true);
    ui->todoTable->verticalHeader()->setVisible(false);
    ui->todoTable->setSortingEnabled(false);
    ui->todoTable->horizontalHeader()->setSectionsClickable(true);
    ui->todoTable->horizontalHeader()->setSortIndicatorShown(true);

    selectedChantierId = -1;
    isUpdateMode = false;
    updateId = -1;

    chantier->initPieChart(ui->chartContainer_2);

    connect(ui->addImage, &QPushButton::clicked, this, &Gemployee::on_addImage_clicked);
    connect(ui->leSearch_2, &QLineEdit::textChanged, this, &Gemployee::on_leSearch_2_textChanged);
    connect(ui->chantierTable, &QTableView::doubleClicked, this, &Gemployee::on_chantierTable_doubleClicked);
    connect(ui->chantierTable, &QTableView::clicked, this, &Gemployee::on_chantierTable_clicked);
    connect(ui->todoTable, &QTableView::doubleClicked, this, &Gemployee::on_todoTable_doubleClicked);
    connect(ui->tableView, &QTableWidget::itemChanged, this, &Gemployee::onTableDataChanged);
    connect(ui->tableView, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked1);
    connect(ui->tableView, &QTableWidget::cellClicked, this, &Gemployee::onTableRowSelected);
    connect(ui->UPDATEButton, &QPushButton::clicked, this, &Gemployee::on_UPDATEButton_clicked);
    connect(ui->pushButtonSort, &QPushButton::clicked, this, &Gemployee::on_pushButtonSort_clicked);
    connect(ui->sendMessage, &QPushButton::clicked, this, &Gemployee::on_sendMessage_clicked);
    connect(ui->userInput, &QLineEdit::returnPressed, this, &Gemployee::on_sendMessage_clicked);
    connect(ui->generatePDF, &QPushButton::clicked, [this]() { R.generatePDF(ui); });
    connect(ui->btnShowStatistics, &QPushButton::clicked, [this]() { R.generateStatistics(ui); });

    // Initial display of resources and statistics
    R.afficher(ui);
    if (!ui->frameStatistics->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->frameStatistics);
        ui->frameStatistics->setLayout(layout);
    }

    QTimer::singleShot(100, [this]() { R.generateStatistics(ui); });
    QTimer::singleShot(100, [this]() { R.afficher(ui); });
    ui->main->setCurrentIndex(0);
    ui->goToEmployee->setStyleSheet("background-color: #929292;");

    // contrôle des entrées
    ui->numeroc->setValidator(new QIntValidator(0, 999999, this));
    // Champs de texte
    QRegularExpression rx("[a-zA-Z]+");
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->fnc->setValidator(validator);
    ui->lnc->setValidator(validator);
    ui->tabf_2->setModel(f.afficher());
    // contrôle des entrées
    ui->numerof_2->setValidator(new QIntValidator(0, 99999999, this));
    // Champs de texte
    ui->namef_2->setValidator(validator);

    int ret = myArduino.connect_arduino();
    switch (ret) {
    case (0):
        qDebug() << "Arduino connected.";
        ui->statusLabel->setText("Arduino connected");
        ui->connectionStatus_4->setText("Connected");
        break;
    case (1):
        qDebug() << "Arduino port is available but cannot be opened.";
        ui->statusLabel->setText("Arduino connection failed");
        ui->connectionStatus_4->setText("Disconnected");
        break;
    case (-1):
        qDebug() << "Arduino not available.";
    }
    // connect(myArduino.getserial(), &QSerialPort::readyRead, this, &Gemployee::checkArduinoData);
    // connect(&myArduino, &Arduino::accessGranted, this, &Gemployee::showAccessGranted);
    // connect(&myArduino, &Arduino::accessDenied, this, &Gemployee::showAccessDenied);


    // connect(myArduino.getserial(), &QSerialPort::readyRead, this, &Gemployee::onReadRFID);

    connect(myArduino.getserial(), &QSerialPort::readyRead, this, [this]() {
        myArduino.read_from_arduino();  // this now emits dataReceived()
    });

    connect(&myArduino, &Arduino::dataReceived, this, &Gemployee::handleArduinoInput);

    connect(ui->tp, &QTableWidget::cellClicked, this, &Gemployee::onTableRowSelected1);
    connect(ui->tp, &QTableWidget::doubleClicked, this, &Gemployee::onRowDoubleClicked2);
    connect(ui->up, &QPushButton::clicked, this, &Gemployee::on_up_clicked);
    connect(ui->pdf, &QPushButton::clicked, this, &Gemployee::generatepdf);
    connect(ui->tri, &QPushButton::clicked, this, &Gemployee::trierParId);
    connect(ui->recherches, &QPushButton::clicked, this, &Gemployee::rechercherProjet);
    connect(ui->stat, &QPushButton::clicked, this, &Gemployee::afficherStatistiques);
    connect(ui->voice, &QPushButton::clicked, this, &Gemployee::on_voice_clicked);
    connect(ui->mail, &QPushButton::clicked, this, &Gemployee::envoyerParEmail);

    speech = new QTextToSpeech(this);

    // Style des éléments UI
    ui->labelTemperature->setStyleSheet("font-size: 14px; margin-left: 20px;");
    ui->labelHumidity->setStyleSheet("font-size: 14px; margin-left: 20px;");
    ui->labelStatus->setStyleSheet("font-size: 14px; font-style: italic;");


}

Gemployee::~Gemployee()
{
    if (chantiermodel) {
        chantiermodel->clear();
        delete chantiermodel;
        chantiermodel = nullptr;
    }

    if (displayModel) {
        delete displayModel;
        displayModel = nullptr;
    }

    if (todoSqlModel) {
        todoSqlModel->clear();
        delete todoSqlModel;
        todoSqlModel = nullptr;
    }

    if (todoDisplayModel) {
        delete todoDisplayModel;
        todoDisplayModel = nullptr;
    }

    if (chantier) {
        delete chantier;
        chantier = nullptr;
    }
    delete ui;
}

void Gemployee::on_confirmButton_3_clicked()
{
    QString id = ui->leCin->text();
    QString nom = ui->leNom->text();
    QString prenom = ui->lePrenom->text();
    QString email = ui->leEmail->text();
    QString poste = ui->leRole->text();
    QString salaire = ui->leSalaire->text();
    QString tel = ui->leTel->text();
    QString mdp = ui->leCin->text();
    QString question = ui->leQuestion->currentText();
    QString reponse = ui->leReponse->text();
    static QRegularExpression nomReg("^[A-Za-z]+$");
    static QRegularExpression emailReg(R"(^[\w.-]+@[\w.-]+\.[a-zA-Z]{2,4}$)");
    static QRegularExpression numReg(R"(^\d+$)");

    if (id.isEmpty() || nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || poste.isEmpty() ||
        salaire.isEmpty() || tel.isEmpty() || mdp.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Tous les champs doivent être remplis.");
        return;
    }
    if (!numReg.match(id).hasMatch() || id.length() != 8) {
        QMessageBox::warning(this, "Erreur", "Le cin ne doit contenir que 8 chiffres.");
        return;
    }
    if (!numReg.match(tel).hasMatch() || tel.length() != 8) {
        QMessageBox::warning(this, "Erreur", "Le tel ne doit contenir que 8 chiffres.");
        return;
    }
    if (!numReg.match(salaire).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le salaire ne doit contenir que des chiffres.");
        return;
    }
    if (!nomReg.match(nom).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le nom ne doit contenir que des lettres.");
        return;
    }

    if (!nomReg.match(prenom).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le prenom ne doit contenir que des lettres.");
        return;
    }
    if (!emailReg.match(email).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Email invalide.");
        return;
    }

    Employee e(id, nom, prenom, email, poste, salaire, mdp, tel, imageData, question, reponse);

    if (e.ajouter()) {
        QMessageBox::information(this, "Success", "Employee ajoute");

        ui->leCin->clear();
        ui->leNom->clear();
        ui->lePrenom->clear();
        ui->leEmail->clear();
        ui->leRole->clear();
        ui->leSalaire->clear();
        ui->leTel->clear();
        ui->img->clear();
        ui->leQuestion->clear();
        ui->leReponse->clear();
        imageData.clear();


        QSqlTableModel *model = em.afficher();
        if (model) {
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        }

    } else {
        QMessageBox::warning(this, "Erreur", "Failed to add employee.");
    }
}


void Gemployee::onRowDoubleClicked(const QModelIndex &index){
    if (index.column() != 0) {
        return;
    }

    int row = index.row();
    QString id = ui->employeeList->model()->data(ui->employeeList->model()->index(row, 0)).toString();

    QMessageBox msgBox;
    msgBox.setWindowTitle("");
    msgBox.setText("Que souhaitez-vous faire avec cet employé ?");

    QPushButton *updateButton = msgBox.addButton("Modifier", QMessageBox::AcceptRole);
    QPushButton *deleteButton = msgBox.addButton("Supprimer", QMessageBox::RejectRole);


    msgBox.exec();

    if (msgBox.clickedButton() == deleteButton) {
        if (em.supprimer(id)) {
            QSqlTableModel *model = em.afficher();
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        } else {
            QMessageBox::warning(this, "Erreur", "Échec de suppression.");
        }

    }
}




/*void Gemployee::on_pushButton_clicked()
{
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        QMessageBox::warning(this, "Erreur", "Impossible d'accéder à la caméra.");
        return;
    }

    cv::Mat frame;

    while (true) {
        cap >> frame;
        if (frame.empty()) continue;

        cv::imshow("Camera", frame);
        int key = cv::waitKey(1);

        if (key == 's') {
            break;
        }
        if (key == 27) {
            cap.release();
            cv::destroyAllWindows();
            return;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
    QImage qimg(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
    QPixmap pixmap = QPixmap::fromImage(qimg);

    ui->img->setPixmap(pixmap.scaled(ui->img->size(), Qt::KeepAspectRatio));

    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");
}*/



void Gemployee::on_sortButton_clicked()
{
    static bool ascending = true;
    QSqlQueryModel *model = em.sort(ascending);
    ui->employeeList->setModel(model);
    ascending = !ascending;
}



void Gemployee::search(const QString &text) {
    QSqlTableModel* model = em.search(text);
    ui->employeeList->setModel(model);
    ui->employeeList->hideColumn(model->fieldIndex("mdp"));
    ui->employeeList->hideColumn(model->fieldIndex("image"));
}


void Gemployee::on_pdfButton_clicked()
{
    em.pdf();
}

void Gemployee::on_login_clicked()
{
    QString email = ui->leEmail_2->text();
    QString password = ui->leMdp->text();
    if (em.login(email, password)) {
        QString role = em.role(email);
        if (role == "admin" || role == "hr") {
            ui->stackedWidget->setCurrentIndex(0);
            ui->main->setCurrentIndex(0);
            showUi(true);
        } else {
            ui->stackedWidget->setCurrentIndex(0);
            showUi(false);
            disconnect(ui->employeeList, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked);
            ui->employeeList->setEditTriggers(QAbstractItemView::NoEditTriggers);

        }
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid email or password.");
    }

}
void Gemployee::showUi(bool show)
{
    QList<QWidget*> children = ui->employeeFormWidget->findChildren<QWidget*>();

    for (QWidget* child : children) {
        child->setVisible(show);
    }
    ui->statButton->setVisible(show);
}


void Gemployee::on_logoutButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void Gemployee::on_statButton_clicked() {
    ui->stackedWidget_2->setCurrentIndex(1);

    QChartView *chartView = em.createPieChart();
    chartView->setParent(ui->chartContainer);
    chartView->setGeometry(0, 0, ui->chartContainer->width(), ui->chartContainer->height());
    chartView->show();
}




void Gemployee::on_pushButton_2_clicked()
{
    ui->stackedWidget_2->setCurrentIndex(0);
}




void Gemployee::on_forgot_clicked()
{
    QString email = QInputDialog::getText(this, "Password Recovery", "Enter your email:");
    if (email.isEmpty()) return;

    QString correctQuestion = em.getSecurityQuestion(email);
    if (correctQuestion.isEmpty()) {
        QMessageBox::warning(this, "Error", "No account found with this email.");
        return;
    }

    QString correctAnswer = em.getSecurityAnswer(email);


    QComboBox* combo = new QComboBox();
    combo->addItems({
        "Quelle est votre couleur préférée ?",
        "Quel est le nom de votre premier animal ?",
        "Quel est le nom de votre film préféré ?",
        "Quel est le nom de votre ville natale ?",
        "Quelle est la profession de votre père ?",
        "Quelle est votre chanson préférée ?"
    });

    combo->setStyleSheet(R"(
        QComboBox {
            font-family: "Segoe UI", "Arial", sans-serif;
            font-size: 14px;
            border: 2px solid #d1d1d1;
            border-radius: 6px;
            padding: 3px;
            background-color: #f7f7f7;
            selection-background-color: #3498db;
            color: #333;
            transition: border-color 0.3s ease-in-out;
        }

        QComboBox::drop-down {
                border: none;
                background: transparent;
                width: 20px;
            }

            QComboBox::down-arrow {
                image: url(:/icons/Assets/arrow-down.png);
                width: 12px;
                height: 12px;
            }

        QComboBox:hover {
            border: 2px solid #b0b0b0;
        }


        QComboBox:focus {
            border: 2px solid #FFB43E;
            background-color: #ffffff;
        }
    )");

    QWidget widget;
    QVBoxLayout* layout = new QVBoxLayout(&widget);
    QLabel* label = new QLabel("Choose your security question:");
    layout->addWidget(label);
    layout->addWidget(combo);

    QDialog dialog(this);
    dialog.setWindowTitle("Security Question Verification");
    dialog.setLayout(layout);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;

    QString selectedQuestion = combo->currentText();

    if (selectedQuestion != correctQuestion) {
        QMessageBox::warning(this, "Error", "Question de securite incorrect.");
        return;
    }

    QString answer = QInputDialog::getText(this, "Reponse de securite", "Entrer la reponse:");
    if (answer != correctAnswer) {
        QMessageBox::warning(this, "Error", "Reponse Incorrect.");
        return;
    }

    QString newPassword = QInputDialog::getText(this, "New Password", "Enter new password:");
    if (newPassword.isEmpty()) {
        QMessageBox::warning(this, "Error", "Mot de passe invalide.");
        return;
    }

    if (em.resetPassword(email, newPassword)) {
        QMessageBox::information(this, "Success", "Mot de passe change.");
    } else {
        QMessageBox::warning(this, "Error", "Changement errone.");
    }
}

/*void Gemployee::on_pushButton_3_clicked()
{
    if (em.faceLogin(this)) {
        QString email = em.matchedEmail;
        QString role = em.role(email);

        if (role == "admin" || role == "hr") {
            ui->stackedWidget->setCurrentIndex(0);
            showUi(true);
        } else {
            ui->stackedWidget->setCurrentIndex(0);
            showUi(false);
            disconnect(ui->employeeList, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked);
            ui->employeeList->setEditTriggers(QAbstractItemView::NoEditTriggers);
        }

        QMessageBox::information(this, "Success", "Logged in as: " + email);
    }
}*/

void Gemployee::on_addImage_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("select blueprint image"),
        QDir::homePath(),
        tr("images (*.png *.jpg *.jpeg *.bmp)")
        );
    if (!fileName.isEmpty()) {
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            blueprintPath = fileName;
            ui->image->setPixmap(pixmap.scaled(ui->image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            QMessageBox::warning(this, tr("error"), tr("invalid image file selected."));
            blueprintPath.clear();
        }
    }
}

void Gemployee::on_confirmButton_5_clicked()
{
    if (ui->leName->text().isEmpty() || ui->leLocation->text().isEmpty() || ui->lePriority->text().isEmpty() || ui->leProjectId->text().isEmpty()) {
         QMessageBox::warning(this, tr("input error"), tr("please fill all required fields"));
        return;
    }

    QString priority = ui->lePriority->text().toLower();
    if (priority != "low" && priority != "medium" && priority != "high") {
    QMessageBox::warning(this, tr("input error"), tr("priority must be 'low', 'medium', or 'high'"));
    return;
    }

    QByteArray imageData;
    if (!blueprintPath.isEmpty() && QFile::exists(blueprintPath)) {
    QFile file(blueprintPath);
    if (file.open(QIODevice::ReadOnly)) {
        imageData = file.readAll();
        file.close();
        }
    }

    if (isUpdateMode) {
        chantier->update(updateId, ui->leName->text(), ui->leLocation->text(), ui->teDescription->toPlainText(), priority, imageData);
    } else {
        chantier->create(ui->leName->text(), ui->leLocation->text(), ui->teDescription->toPlainText(), priority, imageData, ui->leProjectId->text().toInt());
    }

    ui->leName->clear();
    ui->leLocation->clear();
    ui->teDescription->clear();
    ui->image->clear();
    ui->lePriority->clear();
    ui->leProjectId->clear();
    blueprintPath.clear();
    isUpdateMode = false;
    updateId = -1;
    ui->groupBox->setTitle("Add ConstructionSite");
    chantier->displayTable();
    chantier->updatePieChart();
}


void Gemployee::on_chantierTable_doubleClicked(const QModelIndex &index)
{
    QString constructionName = displayModel->data(displayModel->index(index.row(), 1)).toString();
    if (constructionName.isEmpty()) {
        constructionName = "this row";
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("confirm deletion"),
        tr("are you sure you want to delete '%1'?").arg(constructionName),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        int id = displayModel->data(displayModel->index(index.row(), 0)).toInt();
        chantier->deleteRow(id);
        chantier->displayTable();
        chantier->updatePieChart();
    }
}

void Gemployee::on_chantierTable_clicked(const QModelIndex &index)
{
    isUpdateMode = true;
    ui->groupBox->setTitle("Update ConstructionSite");

    updateId = displayModel->data(displayModel->index(index.row(), 0)).toInt();
    selectedChantierId = updateId;
    QString name = displayModel->data(displayModel->index(index.row(), 1)).toString();
    QString location = displayModel->data(displayModel->index(index.row(), 2)).toString();
    QString description = displayModel->data(displayModel->index(index.row(), 3)).toString();
    QString priority = displayModel->data(displayModel->index(index.row(), 4)).toString();
    QByteArray blueprintData = displayModel->data(displayModel->index(index.row(), 5)).toByteArray();
    int ProjetID = displayModel->data(displayModel->index(index.row(), 6)).toInt();

    ui->leName->setText(name);
    ui->leLocation->setText(location);
    ui->teDescription->setPlainText(description);
    ui->lePriority->setText(priority);
    ui->leProjectId->setText(QString::number(ProjetID));

    if (!blueprintData.isEmpty()) {
        QPixmap pixmap;
        if (pixmap.loadFromData(blueprintData)) {
            ui->image->setPixmap(pixmap.scaled(ui->image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            QFile file(blueprintPath);
            if (file.open(QIODevice::WriteOnly)) {
                file.write(blueprintData);
                file.close();
            }
        } else {
            ui->image->clear();
            blueprintPath.clear();
        }
    } else {
        ui->image->clear();
        blueprintPath.clear();
    }
}


void Gemployee::on_cancelButton_clicked()
{
    isUpdateMode = false;
    updateId = -1;
    ui->leName->clear();
    ui->leLocation->clear();
    ui->teDescription->clear();
    ui->image->clear();
    ui->lePriority->clear();
    ui->image->clear();
    blueprintPath.clear();
    ui->leProjectId->clear();
    ui->groupBox->setTitle("Add ConstructionSite");
}

void Gemployee::on_leSearch_2_textChanged(const QString &text){
    chantier->search(text);
    chantier->updatePieChart();
}

void Gemployee::on_sortButton_2_clicked()
{
    static bool ascending = true;
    qDebug() << "Sorting order:" << (ascending ? "Ascending" : "Descending");  // debug line
    chantier->sortByPriority(ascending);
    chantier->updatePieChart();
    ascending = !ascending;
}



void Gemployee::on_pdfButton_2_clicked()
{
    chantier->generatePdf();
}

void Gemployee::on_AddTask_clicked()
{
    ui->leEmployeeID->clear();
    ui->leTask->clear();
    ui->comboBox->setCurrentIndex(0);
    ui->todoStacked->setCurrentIndex(1);
}


void Gemployee::on_ConfirmTask_clicked()
{
    if (ui->leEmployeeID->text().isEmpty() ||
        ui->leChantierID->text().isEmpty() ||
        ui->leTask->text().isEmpty())
    {
        QMessageBox::warning(this, tr("input Error"), tr("please fill all required fields."));
        return;
    }

    int employeeId = ui->leEmployeeID->text().toInt();
    int chantierId = ui->leChantierID->text().toInt();
    QString taskName = ui->leTask->text();
    QString status = ui->comboBox->currentText();

    chantier->createTask(employeeId, chantierId, taskName, status);

    ui->leEmployeeID->clear();
    ui->leChantierID->clear();
    ui->leTask->clear();
    chantier->displayTasks();

    QMessageBox::information(this, tr("task added"), tr("task added successfully."));

    ui->todoStacked->setCurrentIndex(0);
}


void Gemployee::on_todoTable_doubleClicked(const QModelIndex &index)
{
    int row = index.row();
    int employeeId = todoDisplayModel->data(todoDisplayModel->index(row, 0)).toInt();
    int chantierId = todoDisplayModel->data(todoDisplayModel->index(row, 1)).toInt();
    QString taskName = todoDisplayModel->data(todoDisplayModel->index(row, 2)).toString();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("confirm Deletion"),
        tr("are you sure you want to delete the task '%1'?").arg(taskName),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        chantier->deleteTask(employeeId, chantierId);
        chantier->displayTasks();
    }
}

void Gemployee::on_goPage1_clicked()
{
    ui->main->setCurrentIndex(2);
}


void Gemployee::on_goPage2_clicked()
{
    ui->main->setCurrentIndex(3);
}

void Gemployee::on_addPromptImage_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Select Image"), QDir::homePath(), tr("Images (*.png *.jpg *.jpeg *.bmp)"));
    if (!fileName.isEmpty()) {
        QImage image(fileName);
        if (image.isNull()) {
            QMessageBox::warning(this, tr("error"), tr("invalid image file selected."));
            return;
        }
        promptImagePath = fileName;
        QPixmap pixmap = QPixmap::fromImage(image);
        ui->promptImage->setPixmap(pixmap.scaled(ui->promptImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void Gemployee::on_GenerateButton_clicked()
{
    if (promptImagePath.isEmpty()) {
    QMessageBox::warning(this, tr("error"), tr("no image selected."));
    return;
}
//fix path for multiple displays
QString outputPath = QCoreApplication::applicationDirPath() + "/output.obj";
mesh->setSource(QUrl());
mesh->setSource(QUrl::fromLocalFile(outputPath));
}

bool Gemployee::initializeDatabase()
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("OracleDB");
    db.setUserName("projetarchi");
    db.setPassword("123456");

    if (!db.open()) {
        ui->statusLabel->setText("Database connection failed");
        return false;
    }
    return true;
}

QStringList extractDataFromTable(QTableWidget *table) {
    QStringList data;

    for (int i = 0; i < table->rowCount(); ++i) {
        for (int j = 0; j < table->columnCount(); ++j) {
            QTableWidgetItem *item = table->item(i, j);
            if (item && !data.contains(item->text())) { // Check for null and duplicates
                data.append(item->text());
            }
        }
    }

    return data;
}
void Gemployee::setupAutoComplete() {
    // Extract table data for suggestions
    QStringList tableData = extractDataFromTable(ui->tableView);

    // Set up QCompleter
    QCompleter *completer = new QCompleter(tableData, this);
    completer->setCaseSensitivity(Qt::CaseInsensitive); // Case-insensitive matching
    completer->setCompletionMode(QCompleter::PopupCompletion); // Show suggestions in a popup list

    // Attach completer to the search line edit
    ui->lineEditSearch->setCompleter(completer);
}
void Gemployee::onTableDataChanged() {
    QStringList updatedData = extractDataFromTable(ui->tableView);

    // Delete the previous completer if it exists
    if (ui->lineEditSearch->completer()) {
        delete ui->lineEditSearch->completer();
    }

    // Create a new completer
    QCompleter *newCompleter = new QCompleter(updatedData, this);
    newCompleter->setCaseSensitivity(Qt::CaseInsensitive);
    newCompleter->setCompletionMode(QCompleter::PopupCompletion);

    ui->lineEditSearch->setCompleter(newCompleter);
}


void Gemployee::setupChatUI()
{
    // If chatHistory exists in the .ui file
    if (ui->chatHistory) {
        ui->chatHistory->setReadOnly(true); // Set existing chatHistory to read-only
        qDebug() << "chatHistory found in the .ui file and set to read-only.";
        return;
    }

    // If chatHistory is not defined in the .ui file, initialize it dynamically
    qDebug() << "chatHistory widget not found in the .ui file. Initializing dynamically.";

    QPlainTextEdit *chatHistory = new QPlainTextEdit(this);
    chatHistory->setObjectName("chatHistory");
    chatHistory->setReadOnly(true);

    // Add chatHistory to frame_2's layout
    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->frame_2->layout());
    if (!layout) {
        layout = new QVBoxLayout(ui->frame_2);
        ui->frame_2->setLayout(layout);
    }
    layout->addWidget(chatHistory);

    // Assign dynamically created chatHistory to ui->chatHistory
    ui->chatHistory = chatHistory;
    qDebug() << "chatHistory dynamically initialized and added to frame_2.";
}



void Gemployee::on_sendMessage_clicked()
{
    // Debugging initialization states
    qDebug() << "Checking chatHistory: " << (ui->chatHistory != nullptr);
    qDebug() << "Checking userInput: " << (ui->userInput != nullptr);
    qDebug() << "Checking networkManager: " << (networkManager != nullptr);

    // Ensure chatHistory is initialized
    if (!ui->chatHistory) {
        qDebug() << "Error: chatHistory widget not initialized.";
        QMessageBox::critical(this, "Error", "Chat widget not initialized.");
        return;
    }

    QString message = ui->userInput->text();
    if (message.isEmpty()) {
        ui->chatHistory->appendPlainText("Error: Message cannot be empty.");
        qDebug() << "Error: Empty message input.";
        return;
    }

    ui->chatHistory->appendPlainText("You: " + message); // Display user's message
    ui->userInput->clear(); // Clear the input field

    // Ensure networkManager is initialized
    if (!networkManager) {
        qDebug() << "Error: Network manager not initialized.";
        ui->chatHistory->appendPlainText("Error: Network manager not initialized.");
        QMessageBox::critical(this, "Error", "Network manager not initialized.");
        return;
    }

    // Gemini API endpoint and API key
    QString apiUrl = "https://generativelanguage.googleapis.com/v1beta/models/gemini-2.0-flash:generateContent";
    QString apiKey = "AIzaSyBR3vgOrKX0-AHb6rdZYlWTKp6zQxbVTsw"; // Replace with your actual API key

    // Build URL with query parameter for API key
    QUrl url(QString("%1?key=%2").arg(apiUrl).arg(apiKey));

    // Prepare API request
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // Construct JSON payload
    QJsonObject textObject;
    textObject["text"] = message;

    QJsonObject contentPart;
    contentPart["parts"] = QJsonArray{textObject};

    QJsonObject requestBody;
    requestBody["contents"] = QJsonArray{contentPart};

    QJsonDocument jsonDoc(requestBody);
    QByteArray requestData = jsonDoc.toJson();

    // Debug payload
    qDebug() << "Sending POST request to:" << apiUrl;
    qDebug() << "Payload:" << requestData;

    // Send POST request
    QNetworkReply *reply = networkManager->post(request, requestData);

    // Handle API response
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() != QNetworkReply::NoError) {
            QString errorDetails = QString("Error: %1\nStatus Code: %2")
            .arg(reply->errorString())
                .arg(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
            ui->chatHistory->appendPlainText(errorDetails);
            qDebug() << "API Error:" << errorDetails;
            reply->deleteLater();
            return;
        }

        QByteArray response = reply->readAll();
        qDebug() << "Response from Gemini API:" << response;

        // Parse JSON response
        QJsonParseError parseError;
        QJsonDocument jsonResponse = QJsonDocument::fromJson(response, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            ui->chatHistory->appendPlainText("Error: Failed to parse JSON response.");
            qDebug() << "JSON Parse Error:" << parseError.errorString();
            reply->deleteLater();
            return;
        }

        if (!jsonResponse.isObject()) {
            ui->chatHistory->appendPlainText("Error: Invalid JSON response format.");
            qDebug() << "Unexpected response format:" << response;
            reply->deleteLater();
            return;
        }

        // Extract bot's reply from the nested JSON structure
        QJsonObject responseObject = jsonResponse.object();
        QString botMessage;
        if (responseObject.contains("candidates")) {
            QJsonArray candidatesArray = responseObject["candidates"].toArray();
            if (!candidatesArray.isEmpty()) {
                QJsonObject firstCandidate = candidatesArray.first().toObject();
                if (firstCandidate.contains("content")) {
                    QJsonObject contentObject = firstCandidate["content"].toObject();
                    QJsonArray partsArray = contentObject["parts"].toArray();
                    if (!partsArray.isEmpty()) {
                        botMessage = partsArray.first().toObject()["text"].toString();
                    }
                }
            }
        }

        if (!botMessage.isEmpty()) {
            ui->chatHistory->appendPlainText("Bot: " + botMessage);
            qDebug() << "Bot message successfully appended to chat history.";
        } else {
            ui->chatHistory->appendPlainText("Error: Unable to extract response text.");
            qDebug() << "Invalid response or missing 'text' field in response.";
        }

        reply->deleteLater();
    });
}void Gemployee::onTableRowSelected(int row, int column)
{
    Q_UNUSED(column);

    selectedRow = row;

    // Retrieve values from the selected row
    QString price = ui->tableView->item(row, 2)->text();
    QString quantity = ui->tableView->item(row, 3)->text();
    QString type = ui->tableView->item(row, 1)->text();
    QString idFournisseur = ui->tableView->item(row, 4)->text(); // Added: Retrieve IDFOURNISSEUR from column 4

    // Set the values in the UI fields
    ui->lineEditPrix->setText(price);
    ui->lineEditQuantity->setText(quantity);
    ui->lineEditType->setText(type);
    ui->lineEditIDf->setText(idFournisseur); // Added: Set IDFOURNISSEUR in its corresponding field
}



// Adding Resources
#include <QPropertyAnimation>
#include <QTimer>
#include <QTableWidgetItem>

void Gemployee::on_ADDButton_clicked()
{
    // Step 1: Add the resource
    R.ajout(ui);  // Add the resource
    R.afficher(ui); // Refresh the table to include the new resource
    R.generateStatistics(ui); // Update statistics if necessary

    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
            if (item) {
                item->setBackground(Qt::yellow); // Highlight color
            }
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }

    // Optional: Show confirmation message
}
// Refreshing Resources
void Gemployee::on_RefreshButton_clicked()
{
    R.afficher(ui);
    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
            if (item) {
                item->setBackground(QColorConstants::Svg::orange); // Highlight color
            }
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }
}

// Handling Row Double-Click
void Gemployee::onRowDoubleClicked1(const QModelIndex &index)
{
    int row = index.row();
    QString id = ui->tableView->model()->data(ui->tableView->model()->index(row, 0)).toString();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete Ressource",
                                                              "Are you sure you want to delete this Ressource?", QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes && R.supprimer(id)) {
        QMessageBox::information(this, "Success", "Ressource deleted successfully.");
        on_RefreshButton_clicked();
    } else {
        QMessageBox::warning(this, "Error", "Failed to delete Ressource.");
    }
    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }
}

// Updating Resources
void Gemployee::on_UPDATEButton_clicked()
{
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne d'abord !");
        return;
    }

    // Retrieve inputs
    QString newType = ui->lineEditType->text();
    QString newPrice = ui->lineEditPrix->text();
    QString newQuantity = ui->lineEditQuantity->text();
    QString newIDFournisseur = ui->lineEditIDf->text(); // Added: Retrieve IDFOURNISSEUR

    // Validate inputs
    if (newType.isEmpty() || newPrice.isEmpty() || newQuantity.isEmpty() || newIDFournisseur.isEmpty()) {
        QMessageBox::warning(this, "Champs vides", "Veuillez remplir tous les champs, y compris IDFOURNISSEUR !");
        return;
    }

    double priceValue = newPrice.toDouble();
    int quantityValue = newQuantity.toInt();

    if (priceValue <= 0 || quantityValue <= 0) {
        QMessageBox::warning(this, "Valeurs invalides", "Le prix et la quantité doivent être des nombres positifs !");
        return;
    }

    // Get selected resource ID
    QString id = ui->tableView->item(selectedRow, 0)->text();

    // Update table view
    ui->tableView->setItem(selectedRow, 1, new QTableWidgetItem(newType));
    ui->tableView->setItem(selectedRow, 2, new QTableWidgetItem(newPrice));
    ui->tableView->setItem(selectedRow, 3, new QTableWidgetItem(newQuantity));
    ui->tableView->setItem(selectedRow, 4, new QTableWidgetItem(newIDFournisseur)); // Added: Update IDFOURNISSEUR in the table

    // Call update function with all fields
    bool success = R.update(newPrice, newQuantity, newType, id, newIDFournisseur); // Added: Pass newIDFournisseur

    if (success) {
        // Optional: Show success message (if desired)
        qDebug() << "Update successful!";
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la mise à jour des données !");
    }

    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
            if (item) {
                item->setBackground(Qt::yellow); // Highlight color
            }
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }
}// Sorting Resources
void Gemployee::on_pushButtonSort_clicked()
{
    ui->tableView->clearContents();
    R.tri(ui);
    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }
}

// Searching Resources
void Gemployee::on_pushButtonSearch_clicked()
{
    ui->tableView->clearContents();
    R.search(ui);
    // Step 2: Get the new row (assuming it is the last row)
    int newRow = ui->tableView->rowCount() - 1; // Last row after adding

    if (newRow >= 0) { // Ensure the table has rows
        // Add sample animation: Fade-in effect for the new row
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
        ui->tableView->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000); // 1 second duration
        animation->setStartValue(0.0); // Start invisible
        animation->setEndValue(1.0);   // Fade to fully visible
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        // Optional: Highlight the new row for better visibility
        for (int col = 0; col < ui->tableView->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableView->item(newRow, col);
            if (item) {
                item->setBackground(Qt::yellow); // Highlight color
            }
        }

        // Reset the highlight after a delay
        QTimer::singleShot(2000, this, [this, newRow]() {
            for (int col = 0; col < ui->tableView->columnCount(); ++col) {
                QTableWidgetItem *item = ui->tableView->item(newRow, col);
                if (item) {
                    item->setBackground(Qt::white); // Reset to default
                }
            }
        });
    }
}

// void Gemployee::onReadRFID()
// {

//     QByteArray data = myArduino.getserial()->readLine();
//     QString uid = QString(data).trimmed();

//     // Validate UID format (adjust regex according to your UID format)
//     QRegularExpression uidRegex("^[0-9A-F]{8}$"); // Example for 8-character hex UIDs
//     if(!uidRegex.match(uid).hasMatch()) {
//         qDebug() << "Invalid UID format:" << uid;
//         return;
//     }

//     static QString lastUID;
//     if(uid == lastUID) {
//         qDebug() << "Duplicate UID ignored:" << uid;
//         return;
//     }

//     lastUID = uid;
//     qDebug() << "Valid UID scanned:" << uid;

//     // Process the UID
//     ui->rfidUID_4->setText(uid);

//     // NEW: Look up supplier information
//     QSqlQuery query;
//     query.prepare("SELECT NOM FROM FOURNISSEUR1 WHERE ID = :uid");
//     query.bindValue(":uid", uid);

//     QString supplierName = "Nom inconnu"; // Default value

//     if(query.exec() && query.next()) {
//         supplierName = query.value(0).toString();
//         qDebug() << "Found supplier:" << supplierName;
//     } else {
//         qDebug() << "Supplier not found or error:" << query.lastError().text();
//     }

//     // Log the RFID event
//     logRFIDEvent(uid);

//     // Send data to Arduino for LCD display
//     QString currentDate = QDate::currentDate().toString("yyyy-MM-dd");
//     myArduino.write_to_arduino1(currentDate.toUtf8() + "\n");
//     myArduino.write_to_arduino1(supplierName.toUtf8() + "\n");

//     updateLCD("UID: " + uid, "Fournisseur: " + supplierName);
// }

void Gemployee::handleArduinoInput(const QString &input)
{
    if (input.toInt() > 0) {
        QString code = input.left(input.length());
        if (myArduino.checkID(code)) {
            showAccessGranted();
        } else {
            showAccessDenied();
            qDebug() << input << "hey"<< code;
        }
    }
    else if (QRegularExpression("^[0-9A-F]{8}$").match(input).hasMatch()) {
        static QString lastUID;
        if (input == lastUID) return;
        lastUID = input;

        ui->rfidUID_4->setText(input);
        QSqlQuery query;
        query.prepare("SELECT NOM FROM FOURNISSEUR1 WHERE ID = :uid");
        query.bindValue(":uid", input);

        QString supplierName = "Nom inconnu";
        if (query.exec() && query.next()) {
            supplierName = query.value(0).toString();
        }

        logRFIDEvent(input);
            QString currentDate = QDate::currentDate().toString("yyyy-MM-dd");
            myArduino.write_to_arduino1(currentDate.toUtf8() + "\n");
            myArduino.write_to_arduino1(supplierName.toUtf8() + "\n");

        updateLCD("UID: " + input, "Fournisseur: " + supplierName);
    }
}

void Gemployee::logRFIDEvent(const QString &uid)
{
    QSqlQuery query;
    query.prepare("INSERT INTO FOURNISSEUR_LIVRAISON (IDFOURNISSEUR, DATE_L) "
                  "VALUES (:id, TO_DATE(:date, 'YYYY-MM-DD'))");
    query.bindValue(":id", uid);
    query.bindValue(":date", QDate::currentDate().toString("yyyy-MM-dd"));

    if(query.exec()) {
        qDebug() << "UID inserted successfully:" << uid;
    } else {
        qDebug() << "Database error:" << query.lastError().text();
    }
}

void Gemployee::onSendDataClicked()
{
    QString customMessage = ui->customMessageEdit_4->text();
    if (!customMessage.isEmpty()) {
        myArduino.write_to_arduino1(customMessage.toUtf8() + "\n");
        updateLCD("Custom Message:", customMessage);
    }
}

void Gemployee::updateLCD(const QString &line1, const QString &line2)
{
    ui->lcdLine1_4->setText(line1);
    ui->lcdLine2_4->setText(line2);
    ui->statusLabel->setText("LCD updated");
}

void Gemployee::chargerListeProjets()
{
    QMap<int, QString> projets = c.recupererListeProjets();

    for (auto it = projets.begin(); it != projets.end(); ++it) {
        ui->chargerListeProjets->addItem(it.value(), it.key());
    }
}



//ajouter done
void Gemployee::on_ajouter_clicked()
{
    QString nom = ui->fnc->text().trimmed();
    QString prenom = ui->lnc->text().trimmed();
    QString email = ui->emailc->text().trimmed();
    int phone = ui->numeroc->text().toUInt();
    QString date = ui->datec->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || date.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant d'ajouter.");
        return;
    }

    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }

    // Vérification que la date est future
    QDate selectedDate = ui->datec->date();
    QDate today = QDate::currentDate();
    if (selectedDate <= today) {
        QMessageBox::warning(this, "Date invalide", "La date doit être supérieure à aujourd'hui !");
        return;
    }

    if (ui->chargerListeProjets->currentIndex() == -1) {
        QMessageBox::warning(this, "Projet manquant", "Veuillez sélectionner un projet !");
        return;
    }

    int idProjet = ui->chargerListeProjets->currentData().toInt();
    Clients f(nom, prenom, email, phone, date);
    bool test = f.ajouterAvecProjet(idProjet);

    if (test) {
        QMessageBox::information(this, "Succès", "Client et projet ajoutés avec succès !");
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->chargerListeProjets->setCurrentIndex(0);
        ui->tabc->setModel(c.afficher());
        ui->tableView_2->setModel(c.avoir());
    } else {
        QMessageBox::critical(this, "Erreur", "Ajout du client ou association au projet échouée.");
    }
}

//update done
void Gemployee::on_pushbutton_update_clicked()
{
    QString nom = ui->lnc->text().trimmed();
    QString prenom = ui->fnc->text().trimmed();
    QString email = ui->emailc->text().trimmed();
    int phone = ui->numeroc->text().toUInt();
    QString date = ui->datec->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || date.isEmpty() || phone == 0|| id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant de modifier.");
        return;
    }

    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    QDate selectedDate = ui->datec->date(); // Récupération de la date sélectionnée
    // Vérification que la date est future
    QDate today = QDate::currentDate();
    if (selectedDate <= today) {
        QMessageBox::warning(this, "Date invalide", "La date doit être supérieure à aujourd'hui !");
        return;
    }
    bool test = c.modifier(id,nom,prenom, email, phone,date);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Clients modifié\nClick to cancel"), QMessageBox::Cancel);
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("modification non effectué"), QMessageBox::Cancel);
    }
}
//delete done
void Gemployee::on_pushbutton_delete_clicked()
{
    if (id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez entrer un ID valide.");
        return;
    }

    bool test = c.supprimer(id);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("CLient supprimé\nClick to cancel"), QMessageBox::Cancel);
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->tabc->setModel(c.afficher());
        ui->tableView_2->setModel(c.avoir());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Suppression non effectuée"), QMessageBox::Cancel);
    }
}
// remplissage done
void Gemployee::on_tabc_activated(const QModelIndex &index)
{


    QString val = ui->tabc->model()->data(index).toString();
    id = val.toInt();

    QString nom, prenom, email, dateContrat, tel;

    if (c.recupererClientParId(id, nom, prenom, email, dateContrat, tel)) {
        ui->lnc->setText(nom);
        ui->fnc->setText(prenom);
        ui->emailc->setText(email);
        ui->datec->setDate(QDate::fromString(dateContrat, "dd/MM/yyyy")); // adapte si nécessaire
        ui->numeroc->setText(tel);
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de récupérer les données du client.");
    }
}



// trie done
void Gemployee::on_comboBox_2_currentIndexChanged(int index)
{
    if(index==0){
        ui->tabc->setModel(c.trieFirst());
    }
    if(index==1){
        ui->tabc->setModel(c.trieLast());
    }
    if(index==2){
        ui->tabc->setModel(c.trieId());
    }
}

// chercher done
void Gemployee::on_lineEdit_6_textChanged(const QString &arg1)
{
    QSqlQueryModel* model = c.rechercherClients(arg1);

    if (model->rowCount() > 0) {
        ui->tabc->setModel(model);
    } else {
        QMessageBox::critical(this, "Recherche", "Aucun résultat trouvé !");
        ui->lineEdit_6->clear();
    }
}


// PDF done
void Gemployee::on_pushButton_10_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Choisir un dossier"), "/home", QFileDialog::ShowDirsOnly);
    if (dir.isEmpty())
        return;

    QString fichierPdf = dir + "/PdfList.pdf";
    if (c.genererPdfListeClients(fichierPdf)) {
        int reponse = QMessageBox::question(this, "Générer PDF", "PDF enregistré ! Voulez-vous l’ouvrir ?",
                                            QMessageBox::Yes | QMessageBox::No);
        if (reponse == QMessageBox::Yes) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(fichierPdf));
        }
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la génération du PDF.");
    }
}

// stats done
void Gemployee::on_STAT_clicked()
{
    QMap<int, int> data = c.statistiquesContratsParMois();

    QStringList months = {"January", "February", "March", "April", "May", "June",
                          "July", "August", "September", "October", "November", "December"};

    QList<int> rendezvousCounts(12, 0);
    for (int month = 1; month <= 12; ++month) {
        rendezvousCounts[month - 1] = data.value(month, 0);
    }

    QBarSet *set = new QBarSet("DATE_CONTRAT");
    for (int count : rendezvousCounts) {
        *set << count;
    }

    QBarSeries *series = new QBarSeries();
    series->append(set);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Nombre de contrats par mois");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(months);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre de contrats");
    axisY->setLabelFormat("%i");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->resize(1000, 500);
    chartView->show();
}

// notification sms
void Gemployee::on_pushButton_TRI1_2_clicked()
{
    QString message = c.getMessageDeRappel(id); // `id` est l'ID du client sélectionné

    if (!message.isEmpty()) {
        sender.sendSms("+21697967146", message);
            // Ou utiliser SmsSender si tu préfères
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de générer le message.");
    }
}


void Gemployee::verifierEtAfficherRessourcesEpuisees()
{
    Clients c;
    QStringList ids = c.verifierQuantiteZero();

    if (!ids.isEmpty()) {
        QString message = "Les ressources suivantes ont une quantité nulle :\n";
        for (const QString& id : ids) {
            message += "• ID " + id + "\n";
        }

        // 🔴 Envoyer "1" à Arduino (buzzer ON)
        myArduino.write_to_arduino(QByteArray("1"));

        QMessageBox::warning(this, "Quantité épuisée", message);
    } else {
        qDebug() << "✅ Toutes les ressources ont une quantité > 0.";

        // 🟢 Envoyer "0" à Arduino (buzzer OFF)
        myArduino.write_to_arduino(QByteArray("0"));
    }
}

void Gemployee::on_pushButton_verifRessources_clicked()
{
    verifierEtAfficherRessourcesEpuisees();
}


// ajouter
void Gemployee::on_push_Button_add_5_clicked()
{
    QString name = ui->namef_2->text().trimmed();
    QString adress = ui->adressef_2->text().trimmed();
    QString email = ui->mailf_2->text().trimmed();
    int phone = ui->numerof_2->text().toUInt();

    if (name.isEmpty() || adress.isEmpty() || email.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant d'ajouter.");
        return;
    }
    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    Fournisseurs f(name, adress, email, phone);
    bool test = f.ajouter();
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Fournisseur ajouté\nClick to cancel"), QMessageBox::Cancel);
        ui->namef_2->clear();
        ui->adressef_2->clear();
        ui->numerof_2->clear();
        ui->mailf_2->clear();
        ui->tabf_2->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("Ajout non effectué"), QMessageBox::Cancel);
    }
}

// supprimer
void Gemployee::on_pushButton_c_4_clicked()
{
    if (id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez entrer un ID valide.");
        return;
    }

    bool test = f.supprimer(id);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Fournisseur supprimé\nClick to cancel"), QMessageBox::Cancel);
        ui->namef_2->clear();
        ui->adressef_2->clear();
        ui->numerof_2->clear();
        ui->mailf_2->clear();
        ui->tabf_2->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Suppression non effectuée"), QMessageBox::Cancel);
    }
}

// modifier
void Gemployee::on_pushButton_c_3_clicked()
{
    QString name = ui->namef_2->text().trimmed();
    QString adress = ui->adressef_2->text().trimmed();
    QString email = ui->mailf_2->text().trimmed();
    int phone = ui->numerof_2->text().toUInt();

    if (id == 0 || name.isEmpty() || adress.isEmpty() || email.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant de modifier.");
        return;
    }
    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    bool test = f.modifier(id, name, adress, email, phone);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Modifié\nClick to cancel"), QMessageBox::Cancel);
        ui->namef_2->clear();
        ui->adressef_2->clear();
        ui->numerof_2->clear();
        ui->mailf_2->clear();
        ui->tabf_2->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Modification non effectuée"), QMessageBox::Cancel);
    }
}

// remplissage auto
void Gemployee::on_tabf_2_activated(const QModelIndex &index)
{
    QString val = ui->tabf_2->model()->data(index).toString();
    int idInt = val.toInt();

    Fournisseurs f;
    QVariantMap fournisseur = f.getFournisseurParID(idInt);

    if (!fournisseur.isEmpty()) {
        id = fournisseur["id"].toInt();
        ui->namef_2->setText(fournisseur["nom"].toString());
        ui->adressef_2->setText(fournisseur["adresse"].toString());
        ui->mailf_2->setText(fournisseur["email"].toString());
        ui->numerof_2->setText(fournisseur["tel"].toString());
    }
}

void Gemployee::on_comboBox_4_currentIndexChanged(int index)
{
    if (index == 0) {
        ui->tabf_2->setModel(f.trierParId());
    }
    if (index == 1) {
        ui->tabf_2->setModel(f.trierParNom());
    }
    if (index == 2) {
        ui->tabf_2->setModel(f.trierParPhone());
    }
}
// recherche
void Gemployee::on_lineEdit_9_textChanged(const QString &arg1)
{
    Fournisseurs f;
    QSqlQueryModel* model = f.rechercherFournisseurs(arg1);

    if (model) {
        ui->tabf_2->setModel(model);
    } else {
        QMessageBox::critical(this, "Recherche", "Aucun résultat trouvé.");
        ui->lineEdit_9->clear();
    }
}

// ¨PDF
void Gemployee::on_push_Button_add_6_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Choisir un dossier"),
                                                    "/home",
                                                    QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    if (dir.isEmpty())
        return;

    QString filePath = dir + "/PdfList.pdf";
    Fournisseurs fournisseur;
    QString errorMsg;

    if (!fournisseur.exportListeFournisseursPDF(filePath, errorMsg)) {
        QMessageBox::critical(this, "Erreur PDF", "Échec lors de la génération du PDF :\n" + errorMsg);
        return;
    }

    int reponse = QMessageBox::question(this, "Générer PDF", "<PDF enregistré>... Voulez-vous l'afficher ?",
                                        QMessageBox::Yes | QMessageBox::No);
    if (reponse == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    }
}

// qr code
void Gemployee::on_push_Button_add_7_clicked()
{
    int tabeq = ui->tabf_2->currentIndex().row();
    if (tabeq < 0) {
        QMessageBox::warning(this, "QR Code", "Veuillez sélectionner un fournisseur dans le tableau.");
        return;
    }

    QVariant idd = ui->tabf_2->model()->data(ui->tabf_2->model()->index(tabeq, 0));
    QString id = idd.toString();

    Fournisseurs fournisseur;
    QString nom, adresse, email, tel, errorMsg;

    if (!fournisseur.getFournisseurById(id, nom, adresse, email, tel, errorMsg)) {
        QMessageBox::critical(this, "Erreur", errorMsg);
        return;
    }

    QString qrText = "CODE:\t" + id +
                     "\nNOM:\t" + nom +
                     "\nadresse:\t" + adresse +
                     "\nemail:\t" + email +
                     "\ntel:\t" + tel;

    QrCode qr = QrCode::encodeText(qrText.toUtf8().constData(), QrCode::Ecc::HIGH);

    QImage im(qr.getSize(), qr.getSize(), QImage::Format_RGB888);
    for (int y = 0; y < qr.getSize(); y++) {
        for (int x = 0; x < qr.getSize(); x++) {
            int color = qr.getModule(x, y);
            im.setPixel(x, y, color == 0 ? qRgb(254, 254, 254) : qRgb(0, 0, 0));
        }
    }

    im = im.scaled(150, 150);
    ui->qr_2->setPixmap(QPixmap::fromImage(im));
}

// text to speech
void Gemployee::on_push_Button_add_8_clicked()
{
    QTextToSpeech *speech = new QTextToSpeech(this);
    speech->setLocale(QLocale::English);
    speech->setVoice(speech->availableVoices().first());
    speech->say("Hello everyone , " + ui->namef_2->text() + "is required in administration");
}



/*void Gemployee::on_searchAndDisplayOnLCDButton_2_clicked()
{
    QString idText = ui->lineEdit_search_LCD_2->text();
    int id = idText.toInt();

    Fournisseurs fournisseur;
    QString nom, time, errorMsg;

    if (fournisseur.checkInFournisseur(id, nom, time, errorMsg)) {
        // Tout s'est bien passé
        QString fullMessage = nom + " est arrive\n" + time;
        A.write_to_arduino(fullMessage.toUtf8() + "\n");
        qDebug() << "Check-in réussi pour" << nom;
    } else {
        // Erreur ou fournisseur introuvable
        QString message = "Erreur : " + errorMsg;
        A.write_to_arduino(message.toUtf8() + "\n");
        QMessageBox::warning(this, "Erreur", errorMsg);
        qDebug() << "Échec du check-in :" << errorMsg;
    }
}*/

void Gemployee::envoyerParEmail() {
    // 1. Verify project selection
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Erreur", "Aucun projet sélectionné !");
        return;
    }

    // 2. Get and sanitize project data
    QString projectId = ui->tp->item(selectedRow, 0)->text();
    QString rawProjectName = ui->tp->item(selectedRow, 1)->text();

    // Advanced sanitization
    QString cleanProjectName = rawProjectName.trimmed()
                                   .remove('\n').remove('\r')
                                   .normalized(QString::NormalizationForm_KC)
                                   .replace(QRegularExpression("\\s+"), " ");

    qDebug() << "Nom du projet nettoyé:" << cleanProjectName
             << "Hex:" << cleanProjectName.toUtf8().toHex();

    // 3. Find client email based on projectId
    QSqlQuery query;
    query.prepare("SELECT c.EMAIL "
                  "FROM CLIENTS c "
                  "INNER JOIN AVOIR a ON c.ID = a.IDCLIENT "
                  "INNER JOIN PROJET p ON :id = a.IDPROJET");
    query.bindValue(":id", projectId);

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur SQL",
                              "Erreur de requête:\n" + query.lastError().text());
        return;
    }

    if (!query.next()) {
        QMessageBox::warning(this, "Aucun client trouvé",
                             "Aucun client trouvé pour ce projet.");
        return;
    }

    QString clientEmail = query.value(0).toString();

    // 4. Prepare and send email
    try {
        MimeMessage message;

        // Configure sender (replace with your credentials)
        EmailAddress sender("your.email@company.com", "Gestionnaire de Projets");
        message.setSender(sender);

        EmailAddress recipient(clientEmail, "Client");
        message.addTo(recipient);

        message.setSubject(QString("Détails du Projet %1").arg(projectId));

        QString body = QString(
                           "Bonjour,\n\n"
                           "Détails du projet %1 - %2:\n\n"
                           "• Budget: %3\n"
                           "• Statut: %4\n"
                           "• Période: %5 au %6\n\n"
                           "Cordialement,\n"
                           "Votre équipe").arg(
                               projectId,
                               cleanProjectName,
                               ui->tp->item(selectedRow, 2)->text(),
                               ui->tp->item(selectedRow, 3)->text(),
                               ui->tp->item(selectedRow, 4)->text(),
                               ui->tp->item(selectedRow, 5)->text());

        MimeText text;
        text.setText(body);
        message.addPart(&text);

        // SMTP Configuration (replace with your server details)
        SmtpClient smtp("smtp.gmail.com", 465, SmtpClient::SslConnection);

        smtp.connectToHost();
        if (!smtp.waitForReadyConnected(3000)) {
            throw std::runtime_error("Connexion au serveur échouée");
        }

        smtp.login("brahimsakka2004@gmail.com", "mdbdnxdxeyydkojg");
        if (!smtp.waitForAuthenticated(3000)) {
            throw std::runtime_error("Authentification échouée");
        }

        smtp.sendMail(message);
        if (!smtp.waitForMailSent(3000)) {
            throw std::runtime_error("Échec d'envoi");
        }

        QMessageBox::information(this, "Succès", "Email envoyé avec succès !");

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }
}


void Gemployee::on_voice_clicked()
{
    if (!audioInput) {
        startRecording();
        QMessageBox::information(this, "Enregistrement", "Parlez maintenant...");
    } else {
        stopRecording();
        processAudioBuffer();
    }
}

void Gemployee::startRecording()
{
    // Configure the audio format
    QAudioFormat format;
    format.setSampleRate(16000);
    format.setChannelCount(1);
    format.setSampleFormat(QAudioFormat::Int16);

    // Retrieve the default audio input device
    QAudioDevice inputDevice = QMediaDevices::defaultAudioInput();
    if (inputDevice.isNull()) {
        QMessageBox::critical(this, "Erreur", "Aucun périphérique d'entrée audio trouvé");
        return;
    }

    // Verify if the format is supported
    if (!inputDevice.isFormatSupported(format)) {
        QMessageBox::critical(this, "Erreur", "Format audio non supporté");
        return;
    }

    // Create and open the buffer
    audioBuffer = new QBuffer(this);
    audioBuffer->open(QIODevice::WriteOnly);

    // Create the audio input object using QAudioSource
    audioInput = new QAudioSource(inputDevice, format, this);
    audioInput->start(audioBuffer); // Start recording into the buffer
}

void Gemployee::stopRecording()
{
    if (audioInput) {
        audioInput->stop();
        delete audioInput;
        audioInput = nullptr;
    }

    if (audioBuffer) {
        audioBuffer->close();
    }
}

void Gemployee::processAudioBuffer()
{
    if (!audioBuffer) {
        QMessageBox::warning(this, "Erreur", "Aucun enregistrement à traiter");
        return;
    }

    // Get the audio data
    QByteArray audioData = audioBuffer->data();

    // Clean up buffer
    delete audioBuffer;
    audioBuffer = nullptr;

    // Call recognizeSpeech with the audio data
    QString recognizedText = recognizeSpeech(audioData);

    if (!recognizedText.isEmpty()) {
        QStringList parts = recognizedText.split(",");

        if (parts.size() >= 5) {
            ui->nom->setText(parts[0].trimmed());
            ui->budget->setText(parts[1].trimmed());
            ui->statue->setText(parts[2].trimmed());

            // Parse dates
            QDate dateDebut = QDate::fromString(parts[3].trimmed(), "dd/MM/yyyy");
            QDate dateFin = QDate::fromString(parts[4].trimmed(), "dd/MM/yyyy");

            if (dateDebut.isValid() && dateFin.isValid()) {
                ui->date_deb->setDate(dateDebut);
                ui->date_fin->setDate(dateFin);

                // Confirm vocally that the project was added successfully
                if (speech) {
                    speech->say("Projet ajouté avec succès.");
                }

                // Trigger project addition
                on_add_clicked();
            } else {
                QMessageBox::warning(this, "Erreur", "Format de date invalide. Format attendu : jour/mois/année.");
            }
        } else {
            QMessageBox::warning(this, "Erreur", "Format invalide. Dites : 'Nom, Budget, Statut, Date début, Date fin'");
        }
    }
}

QString Gemployee::recognizeSpeech(const QByteArray &audioData)
{
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << "CURL initialization failed";
        return QString();
    }

    CURLcode res;
    std::string responseStr;

    // Prepare headers
    struct curl_slist *headers = nullptr;
    headers = curl_slist_append(headers, "x-rapidapi-key: 791da6c58bmsh0a1da3ec10a35dap11c23ajsn4a7e56d67da9");
    headers = curl_slist_append(headers, "x-rapidapi-host: speech-to-text-ai.p.rapidapi.com");
    headers = curl_slist_append(headers, "Content-Type: application/octet-stream");

    if (!headers) {
        qDebug() << "Failed to set HTTP headers";
        curl_easy_cleanup(curl);
        return QString();
    }

    // Set CURL options
    if (curl_easy_setopt(curl, CURLOPT_URL, "https://speech-to-text-ai.p.rapidapi.com/transcribe") != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_POST, 1L) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, audioData.data()) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(audioData.size())) != CURLE_OK)
    {
        qDebug() << "Failed to set CURL options";
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return QString();
    }

    // Response callback
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, +[](char *ptr, size_t size, size_t nmemb, void *userdata) -> size_t {
        std::string *str = static_cast<std::string *>(userdata);
        str->append(ptr, size * nmemb);
        return size * nmemb;
    });
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseStr);

    // Perform request
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        qDebug() << "CURL error:" << curl_easy_strerror(res);
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return QString();
    }

    // Cleanup CURL objects
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    // Parse JSON response
    QJsonDocument jsonDoc = QJsonDocument::fromJson(QByteArray::fromStdString(responseStr));
    if (!jsonDoc.isObject()) {
        qDebug() << "Invalid JSON response:" << QString::fromStdString(responseStr);
        return QString();
    }

    QJsonObject obj = jsonDoc.object();
    if (obj.contains("text")) {
        QString recognizedText = obj["text"].toString();
        qDebug() << "Recognized text:" << recognizedText;
        return recognizedText;
    }

    qDebug() << "Response missing 'text' field:" << QString::fromStdString(responseStr);
    return QString();
}

void Gemployee::on_add_clicked()
{
    P.ajout(ui);
    P.afficher(ui);
}

void Gemployee::on_ref_clicked()
{
    P.afficher(ui);
}

void Gemployee::onRowDoubleClicked2(const QModelIndex &index)
{
    int row = index.row();
    if (row < 0 || row >= ui->tp->rowCount()) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne valide !");
        return;
    }

    QString id = ui->tp->item(row, 0)->text();
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("Supprimer Projet"),
        tr("Êtes-vous sûr de vouloir supprimer ce projet ?"),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (P.supprimer(id)) {
            QMessageBox::information(this, tr("Succès"), tr("Projet supprimé avec succès."));
            P.afficher(ui);
        } else {
            QMessageBox::critical(this, tr("Erreur"), tr("Échec de la suppression du projet."));
        }
    }
}

void Gemployee::onTableRowSelected1(int row, int column)
{
    Q_UNUSED(column);
    selectedRow = row;

    ui->nom->setText(ui->tp->item(row, 1)->text());
    ui->budget->setText(ui->tp->item(row, 2)->text());
    ui->statue->setText(ui->tp->item(row, 3)->text());
    QString dateDebut = ui->tp->item(row, 4)->text();
    QDate datedeb = QDate::fromString(dateDebut, "MM/dd/yyyy");
    ui->date_deb->setDate(datedeb);
    QString dateFin = ui->tp->item(row, 5)->text();
    QDate date = QDate::fromString(dateFin, "MM/dd/yyyy");
    ui->date_fin->setDate(date);

}

void Gemployee::on_up_clicked()
{
    if (selectedRow == -1 || selectedRow >= ui->tp->rowCount()) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne valide !");
        return;
    }

    QString newBudget = ui->budget->text();
    QString newDateDebut = ui->date_deb->text();
    QString newDateFin = ui->date_fin->text();
    QString newNom = ui->nom->text();
    QString newStatut = ui->statue->text();

    if (newBudget.isEmpty() || newDateDebut.isEmpty() || newDateFin.isEmpty() ||
        newNom.isEmpty() || newStatut.isEmpty()) {
        QMessageBox::warning(this, "Champs vides", "Veuillez remplir tous les champs !");
        return;
    }

    bool budgetOk;
    double budgetValue = newBudget.toDouble(&budgetOk);
    if (!budgetOk || budgetValue <= 0) {
        QMessageBox::warning(this, "Valeurs invalides", "Le budget doit être un nombre positif !");
        return;
    }

    QDate dateDebut = QDate::fromString(newDateDebut, "dd/MM/yyyy");
    QDate dateFin = QDate::fromString(newDateFin, "dd/MM/yyyy");

    if (!dateDebut.isValid() || !dateFin.isValid()) {
        QMessageBox::warning(this, "Date invalide", "Le format de la date doit être dd/MM/yyyy !");
        return;
    }

    if (dateDebut > dateFin) {
        QMessageBox::warning(this, "Date invalide", "La date de début doit être avant la date de fin !");
        return;
    }

    QString dbDateDebut = dateDebut.toString("yyyy-MM-dd");
    QString dbDateFin = dateFin.toString("yyyy-MM-dd");
    QString id = ui->tp->item(selectedRow, 0)->text();

    if (P.update(newBudget, dbDateFin, newNom, dbDateDebut, newStatut, id)) {
        P.afficher(ui);
        ui->budget->clear();
        ui->date_deb->clear();
        ui->date_fin->clear();
        ui->nom->clear();
        ui->statue->clear();
        QMessageBox::information(this, "Succès", "Données mises à jour avec succès !");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la mise à jour des données !");
    }
}

void Gemployee::generatepdf()
{
    QString filePath = "projet.pdf";
    QPdfWriter writer(filePath);
    writer.setPageSize(QPageSize::A4);
    writer.setResolution(300);

    QPainter painter(&writer);
    if (!painter.isActive()) {
        QMessageBox::critical(this, "Erreur", "Impossible de dessiner dans le fichier PDF !");
        return;
    }

    int leftMargin = 50;
    int topMargin = 50;
    int rowHeight = 180;
    int colWidth = 340;
    int y = topMargin;

    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(QRect(leftMargin, y, colWidth * 5, rowHeight), Qt::AlignCenter, "Liste des projets");
    y += rowHeight * 2;

    painter.setFont(QFont("Arial", 10, QFont::Bold));
    QStringList headers = {"ID", "Nom", "Budget", "Statut", "Date Début", "Date Fin"};
    for (int i = 0; i < headers.size(); ++i) {
        painter.drawText(QRect(leftMargin + i * colWidth, y, colWidth, rowHeight), Qt::AlignCenter, headers[i]);
    }
    y += rowHeight;

    painter.setFont(QFont("Arial", 10));
    QSqlQuery query("SELECT ID, NOM, BUDGET, STATUE, DATE_DEBUT, DATE_FIN FROM PROJET");
    while (query.next()) {
        for (int i = 0; i < 6; ++i) {
            painter.drawText(QRect(leftMargin + i * colWidth, y, colWidth, rowHeight), Qt::AlignCenter, query.value(i).toString());
        }
        y += rowHeight;

        if (y > writer.height() - 100) {
            writer.newPage();
            y = topMargin;
        }
    }

    painter.end();
    QMessageBox::information(this, "Succès", "Le fichier PDF a été généré avec succès !");
}

void Gemployee::rechercherProjet()
{
    QString critere = ui->recherche->text().trimmed();
    if (critere.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un critère de recherche !");
        return;
    }

    // Clear the projects table (tp) instead of tableWidget
    ui->tp->clearContents();
    ui->tp->setRowCount(0);

    QSqlQuery query;
    // Search in projects table (PROJET) instead of locataire
    query.prepare("SELECT ID, NOM, BUDGET, STATUE, TO_CHAR(DATE_DEBUT, 'YYYY-MM-DD'), TO_CHAR(DATE_FIN, 'YYYY-MM-DD') FROM PROJET "
                  "WHERE NOM LIKE :critere OR STATUE LIKE :critere");
    query.bindValue(":critere", "%" + critere + "%");

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur", "Erreur lors de l'exécution de la requête : " + query.lastError().text());
        return;
    }

    int row = 0;
    while (query.next()) {
        ui->tp->insertRow(row);
        // Only 6 columns for projects (ID, NOM, BUDGET, STATUE, DATE_DEBUT, DATE_FIN)
        for (int col = 0; col < 6; col++) {
            ui->tp->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        row++;
    }

    if (row == 0) {
        QMessageBox::information(this, "Résultat", "Aucun projet trouvé !");
    }
}

void Gemployee::afficherStatistiques()
{
    QSqlQuery query("SELECT STATUE FROM PROJET");

    QMap<QString, int> statusCount;
    int total = 0;

    while (query.next()) {
        QString status = query.value(0).toString().trimmed();
        qDebug() << "Statut trouvé :" << status;

        // Normalize spelling if needed (optional)
        if (status.compare("Terminé", Qt::CaseInsensitive) == 0)
            status = "Terminé";
        else if (status.compare("En cours", Qt::CaseInsensitive) == 0)
            status = "En cours";

        statusCount[status]++;
        total++;
    }

    qDebug() << "Total projets lus :" << total;

    if (total == 0) {
        QMessageBox::information(this, "Statistiques", "Aucun projet à afficher.");
        return;
    }

    // 3. Créer le camembert
    QPieSeries *series = new QPieSeries();

    for (auto it = statusCount.begin(); it != statusCount.end(); ++it) {
        // Calcul du pourcentage
        qreal pourcentage = static_cast<qreal>(it.value()) / total * 100.0;

        // Label affiché dans la légende
        QString label = QString("%1 (%.1f%%)").arg(it.key()).arg(pourcentage);

        // Ajouter la tranche
        QPieSlice *slice = series->append(label, it.value());

        // Couleurs personnalisées
        if (it.key() == "Terminé")
            slice->setColor(QColor("#4CAF50")); // Vert
        else if (it.key() == "En cours")
            slice->setColor(QColor("#2196F3")); // Bleu

        slice->setLabelVisible(false); // Pas de label sur la part
    }

    // 4. Création du graphique
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Répartition des projets par statut");
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->legend()->setFont(QFont("Segoe UI", 10));
    chart->setAnimationOptions(QChart::AllAnimations);

    // 5. Vue du graphique
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // 6. Dialog contenant le graphique
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Statistiques des projets");
    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->addWidget(chartView);
    dialog->resize(600, 500);
    dialog->exec();

    delete dialog;
}


void Gemployee::trierParId()
{
    static bool ascendant = true;
    ui->tp->sortItems(0, ascendant ? Qt::AscendingOrder : Qt::DescendingOrder);
    ui->tri->setText(ascendant ? "Tri ↓" : "Tri ↑");
    ascendant = !ascendant;
}


// void Gemployee::readData()
// {
//     static QByteArray dataBuffer;
//     dataBuffer.append(arduino->readAll());

//     while (dataBuffer.contains('\n')) {
//         int lineEnd = dataBuffer.indexOf('\n');
//         QByteArray line = dataBuffer.left(lineEnd).trimmed();
//         dataBuffer.remove(0, lineEnd + 1);

//         QString data = QString::fromUtf8(line);
//         qDebug() << "Données reçues:" << data;

//         // Parsing
//         QStringList parts = data.split('\t');
//         if (parts.size() >= 2) {
//             QString humidityStr = parts[0].replace("Humidité: ", "").replace(" %", "");
//             QString tempStr = parts[1].replace("Température: ", "").replace(" °C", "");

//             bool ok1, ok2;
//             float humidity = humidityStr.toFloat(&ok1);
//             float temperature = tempStr.toFloat(&ok2);

//             if (ok1 && ok2) {
//                 // Interface update
//                 ui->labelHumidity->setText(QString("Humidité: %1%").arg(humidity, 0, 'f', 1));
//                 ui->labelTemperature->setText(QString("Température: %1°C").arg(temperature, 0, 'f', 1));

//                 QSqlDatabase db = QSqlDatabase::database();
//                 if (!db.isOpen()) {
//                     qDebug() << "Base de données non connectée";
//                     return;
//                 }

//                 if (temperature > 30.0) {
//                     ui->labelStatus->setText("⚠️ Projets en cours mis en pause (T>30°C)");
//                     ui->labelStatus->setStyleSheet("color: red; font-weight: bold;");

//                     QSqlQuery updateQuery;
//                     updateQuery.prepare("UPDATE PROJETARCHI.PROJET SET STATUE = 'En pause' "
//                                         "WHERE UPPER(STATUE) = 'EN COURS'");

//                     if (!updateQuery.exec()) {
//                         qDebug() << "Erreur mise en pause:" << updateQuery.lastError().text();
//                         QMessageBox::critical(this, "Erreur",
//                                               "Échec de la mise en pause:\n" + updateQuery.lastError().text());
//                     } else {
//                         qDebug() << "Projets mis en pause:" << updateQuery.numRowsAffected();
//                         P.afficher(ui);
//                     }

//                 } else if (temperature <= 30.0) {
//                     ui->labelStatus->setText("✅ Projets en marche");
//                     ui->labelStatus->setStyleSheet("color: green;");

//                     QSqlQuery reactivateQuery;
//                     reactivateQuery.prepare("UPDATE PROJETARCHI.PROJET SET STATUE = 'En cours' "
//                                             "WHERE UPPER(STATUE) = 'EN PAUSE'");

//                     if (!reactivateQuery.exec()) {
//                         qDebug() << "Erreur réactivation:" << reactivateQuery.lastError().text();
//                         QMessageBox::critical(this, "Erreur",
//                                               "Échec de la réactivation:\n" + reactivateQuery.lastError().text());
//                     } else {
//                         qDebug() << "Projets réactivés:" << reactivateQuery.numRowsAffected();
//                         P.afficher(ui);
//                     }
//                 }
//             }
//         }
//     }
// }

void Gemployee::checkArduinoData()
{
    myArduino.read_from_arduino();
}
void Gemployee::showAccessGranted()
{
    QMessageBox::information(this, "Access", "Access Granted!");
    QString id = "1";
    QByteArray data = id.toUtf8();
    myArduino.write_to_arduino(data);
}

void Gemployee::showAccessDenied()
{
    QMessageBox::critical(this, "Access", "Access Denied!");
}


void Gemployee::resetNavButtonStyles() {
    QString defaultStyle = "background-color: none;";
    ui->goToEmployee->setStyleSheet(defaultStyle);
    ui->constructionSiteButton->setStyleSheet(defaultStyle);
    ui->resourcesButton->setStyleSheet(defaultStyle);
    ui->clientsButton->setStyleSheet(defaultStyle);
    ui->providersButton->setStyleSheet(defaultStyle);
    ui->projectButton->setStyleSheet(defaultStyle);
}


void Gemployee::on_goToEmployee_clicked()
{
    ui->main->setCurrentIndex(0);
    resetNavButtonStyles();
    ui->goToEmployee->setStyleSheet("background-color: #929292;");
}

void Gemployee::on_constructionSiteButton_clicked()
{
    ui->main->setCurrentIndex(2);
    resetNavButtonStyles();
    ui->constructionSiteButton->setStyleSheet("background-color: #929292;");
}

void Gemployee::on_resourcesButton_clicked()
{
    ui->main->setCurrentIndex(4);
    resetNavButtonStyles();
    ui->resourcesButton->setStyleSheet("background-color: #929292;");
}

void Gemployee::on_clientsButton_clicked()
{
    ui->main->setCurrentIndex(1);
    resetNavButtonStyles();
    ui->clientsButton->setStyleSheet("background-color: #929292;");
}
void Gemployee::on_projectButton_clicked()
{
    ui->main->setCurrentIndex(5);
    resetNavButtonStyles();
    ui->projectButton->setStyleSheet("background-color: #929292;");
}
void Gemployee::on_providersButton_clicked()
{
    ui->main->setCurrentIndex(6);
    resetNavButtonStyles();
    ui->providersButton->setStyleSheet("background-color: #929292;");
};
