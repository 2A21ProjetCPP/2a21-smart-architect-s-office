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
    #include <curl/curl.h>
    #include <QSslSocket>
    #include <QSerialPort>
    #include <QSerialPortInfo>
    //#include <QSmtp>
    #include <QSerialPortInfo>
    // Add this before any includes
#define SMTP_MIME_LIBRARY
#include "SmtpClient-for-Qt/src/smtpclient.h"
#include "mimemessage.h"
#include "mimetext.h"
#include "smtpclient.h"
#include "emailaddress.h"
#include <QtNetworkAuth>
#include "smtpclient.h"
#include "mimemessage.h"
#include "mimetext.h"
#include "emailaddress.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QDebug>

    void GProjet::envoyerParEmail() {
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

        // 3. Find client with bulletproof comparison
        QSqlQuery query;
        query.prepare("SELECT c.EMAIL FROM CLIENTS c "
                      "WHERE TRIM(REPLACE(REPLACE(c.NOM, '\n', ''), '\r', '')) = :cleanName");
        query.bindValue(":cleanName", cleanProjectName);

        if (!query.exec()) {
            QMessageBox::critical(this, "Erreur SQL",
                                  "Erreur de requête:\n" + query.lastError().text());
            return;
        }

        if (!query.next()) {
            // Enhanced debugging
            QSqlQuery debugQuery;
            debugQuery.prepare("SELECT NOM, HEX(NOM) FROM CLIENTS");
            QStringList clientEntries;
            if (debugQuery.exec()) {
                while (debugQuery.next()) {
                    clientEntries << QString("\"%1\" (hex: %2)")
                    .arg(debugQuery.value(0).toString())
                        .arg(debugQuery.value(1).toString());
                }
            }

            QMessageBox::warning(this, "Correspondance exacte requise",
                                 QString("Aucun client trouvé avec le nom exact:\n\n"
                                         "Recherché: \"%1\" (hex: %2)\n\n"
                                         "Clients existants:\n- %3")
                                     .arg(cleanProjectName)
                                     .arg(cleanProjectName.toUtf8().toHex().constData())
                                     .arg(clientEntries.join("\n- ")));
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
        // Configuration de l'interface
        setWindowTitle("Serial Monitor");

        // Style des éléments UI
        ui->labelTemperature->setStyleSheet("font-size: 14px; margin-left: 20px;");
        ui->labelHumidity->setStyleSheet("font-size: 14px; margin-left: 20px;");
        ui->labelStatus->setStyleSheet("font-size: 14px; font-style: italic;");

        // Initialisation de la communication série
        arduino = new QSerialPort(this);
        arduino_is_available = false;

        // Recherche de l'Arduino
        foreach(const QSerialPortInfo &serialPortInfo, QSerialPortInfo::availablePorts()){
            if(serialPortInfo.hasVendorIdentifier() && serialPortInfo.hasProductIdentifier()){
                if((serialPortInfo.vendorIdentifier() == arduino_vendor_id) &&
                    (serialPortInfo.productIdentifier() == arduino_product_id)){
                    arduino_port_name = serialPortInfo.portName();
                    arduino_is_available = true;
                }
            }
        }

        // Configuration de la connexion série
        if(arduino_is_available){
            arduino->setPortName(arduino_port_name);
            arduino->open(QSerialPort::ReadOnly);
            arduino->setBaudRate(QSerialPort::Baud9600);
            arduino->setDataBits(QSerialPort::Data8);
            arduino->setParity(QSerialPort::NoParity);
            arduino->setStopBits(QSerialPort::OneStop);
            arduino->setFlowControl(QSerialPort::NoFlowControl);

            connect(arduino, &QSerialPort::readyRead, this, &GProjet::readData);
        } else {
            QMessageBox::warning(this, "Erreur de port", "Arduino non trouvé!");
        }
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


    GProjet::~GProjet()
    {    if(arduino->isOpen()){
            arduino->close();
        }
        delete ui;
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


    void GProjet::readData()
    {
        static QByteArray dataBuffer;
        dataBuffer.append(arduino->readAll());

        while (dataBuffer.contains('\n')) {
            int lineEnd = dataBuffer.indexOf('\n');
            QByteArray line = dataBuffer.left(lineEnd).trimmed();
            dataBuffer.remove(0, lineEnd + 1);

            QString data = QString::fromUtf8(line);
            qDebug() << "Données reçues:" << data;

            // Parsing
            QStringList parts = data.split('\t');
            if (parts.size() >= 2) {
                QString humidityStr = parts[0].replace("Humidité: ", "").replace(" %", "");
                QString tempStr = parts[1].replace("Température: ", "").replace(" °C", "");

                bool ok1, ok2;
                float humidity = humidityStr.toFloat(&ok1);
                float temperature = tempStr.toFloat(&ok2);

                if (ok1 && ok2) {
                    // Interface update
                    ui->labelHumidity->setText(QString("Humidité: %1%").arg(humidity, 0, 'f', 1));
                    ui->labelTemperature->setText(QString("Température: %1°C").arg(temperature, 0, 'f', 1));

                    QSqlDatabase db = QSqlDatabase::database();
                    if (!db.isOpen()) {
                        qDebug() << "Base de données non connectée";
                        return;
                    }

                    if (temperature > 30.0) {
                        ui->labelStatus->setText("⚠️ Projets en cours mis en pause (T>30°C)");
                        ui->labelStatus->setStyleSheet("color: red; font-weight: bold;");

                        QSqlQuery updateQuery;
                        updateQuery.prepare("UPDATE PROJETARCHI.PROJET SET STATUE = 'En pause' "
                                            "WHERE UPPER(STATUE) = 'EN COURS'");

                        if (!updateQuery.exec()) {
                            qDebug() << "Erreur mise en pause:" << updateQuery.lastError().text();
                            QMessageBox::critical(this, "Erreur",
                                                  "Échec de la mise en pause:\n" + updateQuery.lastError().text());
                        } else {
                            qDebug() << "Projets mis en pause:" << updateQuery.numRowsAffected();
                            P.afficher(ui);
                        }

                    } else if (temperature <= 30.0) {
                        ui->labelStatus->setText("✅ Projets en marche");
                        ui->labelStatus->setStyleSheet("color: green;");

                        QSqlQuery reactivateQuery;
                        reactivateQuery.prepare("UPDATE PROJETARCHI.PROJET SET STATUE = 'En cours' "
                                                "WHERE UPPER(STATUE) = 'EN PAUSE'");

                        if (!reactivateQuery.exec()) {
                            qDebug() << "Erreur réactivation:" << reactivateQuery.lastError().text();
                            QMessageBox::critical(this, "Erreur",
                                                  "Échec de la réactivation:\n" + reactivateQuery.lastError().text());
                        } else {
                            qDebug() << "Projets réactivés:" << reactivateQuery.numRowsAffected();
                            P.afficher(ui);
                        }
                    }
                }
            }
        }
    }
