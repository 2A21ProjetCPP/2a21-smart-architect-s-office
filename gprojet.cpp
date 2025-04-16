#include "projet.h"
#include "gprojet.h"
#include "ui_projet.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QTableWidgetItem>
#include <QRegularExpression>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QDebug>
#include <QVBoxLayout>
#include <QDialog>
#include <QPdfWriter>
#include <QPainter>
#include <QFile>
#include <QAudioInput>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QAudioSource>
#include <QTimer>
#include <QDesktopServices>
#include <QUrlQuery>
#include <QNetworkReply>
#include <QSslConfiguration>
#include <QUrl>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QBuffer>


GProjet::GProjet(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::projet)
    ,audioInput(nullptr)
    , audioBuffer(nullptr)
{
    ui->setupUi(this);

    connect(ui->tp, &QTableWidget::cellClicked, this, &GProjet::onTableRowSelected);
    connect(ui->tp, &QTableWidget::doubleClicked, this, &GProjet::onRowDoubleClicked);
    connect(ui->up, &QPushButton::clicked, this, &GProjet::on_up_clicked);
    connect(ui->pdf, &QPushButton::clicked, this, &GProjet::generatepdf);
    connect(ui->tri, &QPushButton::clicked, this, &GProjet::trierParId);
    connect(ui->recherches, &QPushButton::clicked, this, &GProjet::rechercherProjet);
    connect(ui->stat, &QPushButton::clicked, this, &GProjet::afficherStatistiques);
    connect(ui->voice, &QPushButton::clicked, this, &GProjet::on_voice_clicked);
    connect(ui->mail, &QPushButton::clicked, this, &GProjet::envoyerParEmail);

    speech = new QTextToSpeech(this);

}

void GProjet::on_voice_clicked()
{
    if (!audioInput) {
        startRecording();
        QMessageBox::information(this, "Enregistrement", "Parlez maintenant...");
    } else {
        stopRecording();
        processAudioBuffer();
    }
}

void GProjet::startRecording()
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





void GProjet::stopRecording()
{
    if (audioInput) {
        audioInput->stop();
        delete audioInput;
        audioInput = nullptr;
    }

    if (audioBuffer) {
        audioBuffer->close();
        // Don't delete buffer yet - we need it for processing
    }
}

void GProjet::processAudioBuffer()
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


QString GProjet::recognizeSpeech(const QByteArray &audioData)
{
    QUrl url( "https://speech.googleapis.com/v1/speech:recognize");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // Prepare the JSON payload
    QJsonObject config {
        {"encoding", "LINEAR16"},
        {"sampleRateHertz", 16000},
        {"languageCode", "fr-FR"}
    };

    QJsonObject audio {
        {"content", QString(audioData.toBase64())}  // Encode audio data in Base64
    };

    QJsonObject payload {
        {"config", config},
        {"audio", audio}
    };

    QNetworkAccessManager manager;
    QNetworkReply *reply = manager.post(request, QJsonDocument(payload).toJson());

    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray response = reply->readAll();
        QJsonDocument jsonDoc = QJsonDocument::fromJson(response);
        return jsonDoc["results"][0]["alternatives"][0]["transcript"].toString();
    } else {
        qDebug() << "API Error:" << reply->errorString();
        return QString();
    }
}




GProjet::~GProjet()
{
    delete ui;
}


void GProjet::envoyerParEmail()
{
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Erreur", "Aucun projet sélectionné !");
        return;
    }

    // Récupérer les données du projet
    QString projectId = ui->tp->item(selectedRow, 0)->text();
    QString projectName = ui->tp->item(selectedRow, 1)->text();

    // Récupérer l'email du client depuis la base de données
    QSqlQuery query;
    query.prepare("SELECT c.EMAIL FROM CLIENTS c "
                  "JOIN PROJET p ON c.NOM = p.NOM "
                  "WHERE p.ID = :id");
    query.bindValue(":id", projectId);

    if (!query.exec() || !query.next()) {
        QMessageBox::warning(this, "Erreur", "Client non trouvé pour ce projet !");
        return;
    }

    QString clientEmail = query.value(0).toString();

    // Préparer le corps du message
    QString body = QString(
                       "Bonjour,\n\n"
                       "Voici les détails du projet :\n\n"
                       "Nom du Projet: %1\n"
                       "ID: %2\n"
                       "Budget: %3\n"
                       "Statut: %4\n"
                       "Date de Début: %5\n"
                       "Date de Fin: %6\n\n"
                       "Cordialement,\n"
                       "Votre Application de Gestion de Projets"
                       ).arg(projectName,
                            projectId,
                            ui->tp->item(selectedRow, 2)->text(), // budget
                            ui->tp->item(selectedRow, 3)->text(), // status
                            ui->tp->item(selectedRow, 4)->text(), // start date
                            ui->tp->item(selectedRow, 5)->text()); // end date

    // Configure et envoyer l'email via un service API (exemple avec EmailJS)
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    QUrl url("https://api.emailjs.com/api/v1.0/email/send");

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // Préparer les paramètres pour EmailJS ou tout autre service
    QJsonObject templateParams {
        {"client_email", clientEmail},
        {"project_name", projectName},
        {"project_id", projectId},
        {"email_body", body}
    };

    QJsonObject payload {
        {"service_id", "service_etvaz1h"},       // Remplacez par votre service_id
        {"template_id", "template_v27hm8c"},    // Remplacez par votre template_id
        {"user_id", "D7fjAU8HQzZCGCQZo"},       // Remplacez par votre user_id
        {"template_params", templateParams}
    };

    // Envoi de la requête
    QNetworkReply *reply = manager->post(request, QJsonDocument(payload).toJson());

    // Gérer la réponse de manière asynchrone
    connect(reply, &QNetworkReply::finished, [reply, this]() {
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray response = reply->readAll();
            if (response.contains("OK")) {
                QMessageBox::information(this, "Succès", "Email envoyé avec succès !");
            } else {
                QMessageBox::warning(this, "Avertissement",
                                     "Réponse inattendue du serveur : " + response);
            }
        } else {
            QMessageBox::critical(this, "Erreur",
                                  QString("Erreur %1: %2")
                                      .arg(reply->error())
                                      .arg(reply->errorString()));
        }
        reply->deleteLater();
    });
}

void GProjet::on_add_clicked()
{
    P.ajout(ui);
    P.afficher(ui);  // Auto-refresh after adding
}

void GProjet::on_ref_clicked()
{
    P.afficher(ui);
}

void GProjet::onRowDoubleClicked(const QModelIndex &index)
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
            P.afficher(ui);  // Refresh after deletion
        } else {
            QMessageBox::critical(this, tr("Erreur"), tr("Échec de la suppression du projet."));
        }
    }
}

void GProjet::onTableRowSelected(int row, int column)
{
    Q_UNUSED(column);
    selectedRow = row;

    ui->budget->setText(ui->tp->item(row, 2)->text());
    ui->statue->setText(ui->tp->item(row, 3)->text());
    ui->nom->setText(ui->tp->item(row, 1)->text());
}

void GProjet::on_up_clicked()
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

void GProjet::generatepdf()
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

    int leftMargin = 80;
    int topMargin = 80;
    int rowHeight = 80;
    int colWidth = 210;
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

void GProjet::rechercherProjet()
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

void GProjet::afficherStatistiques()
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


void GProjet::trierParId()
{
    static bool ascendant = true;
    ui->tp->sortItems(0, ascendant ? Qt::AscendingOrder : Qt::DescendingOrder);
    ui->tri->setText(ascendant ? "Tri ↓" : "Tri ↑");
    ascendant = !ascendant;
}

