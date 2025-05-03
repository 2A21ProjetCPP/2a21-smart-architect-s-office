#include "gressources.h"
#include "./ui_gressources.h"
#include "connection.h"
#include <QMessageBox>
#include <QTimer>
#include <QDebug>
#include<QJsonArray>
#include <QPropertyAnimation>
#include <QTableWidgetItem>
#include <QTableWidget>
#include <QGraphicsOpacityEffect>
#include <QCompleter>
#include <QStringList>
#include <QMovie>
#include <QPixmap>
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QDate>
#include <QRegularExpression>
bool GRessources::initializeDatabase()
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("projetarchi");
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
void GRessources::setupAutoComplete() {
    // Extract table data for suggestions
    QStringList tableData = extractDataFromTable(ui->tableView);

    // Set up QCompleter
    QCompleter *completer = new QCompleter(tableData, this);
    completer->setCaseSensitivity(Qt::CaseInsensitive); // Case-insensitive matching
    completer->setCompletionMode(QCompleter::PopupCompletion); // Show suggestions in a popup list

    // Attach completer to the search line edit
    ui->lineEditSearch->setCompleter(completer);
}
void GRessources::onTableDataChanged() {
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

GRessources::GRessources(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::GRessources), R() , networkManager(new QNetworkAccessManager(this))
{
    ui->setupUi(this);
    setWindowTitle("RFID System Control");
    ui->statusLabel->setText("Initializing system...");

    // Initialize systems
    initializeArduino();
    initializeDatabase();

    // Connect signals
    connect(ui->sendButton_4, &QPushButton::clicked, this, &GRessources::onSendDataClicked);
    if (arduino.getserial()->isOpen()) {
        connect(arduino.getserial(), &QSerialPort::readyRead, this, &GRessources::onReadRFID);
    }

    // Initialize chat components
    setupChatUI();
    // Connect UI buttons and signals

    connect(ui->tableView, &QTableWidget::itemChanged, this, &GRessources::onTableDataChanged);
    connect(ui->tableView, &QTableView::doubleClicked, this, &GRessources::onRowDoubleClicked);
    connect(ui->tableView, &QTableWidget::cellClicked, this, &GRessources::onTableRowSelected);
    connect(ui->UPDATEButton, &QPushButton::clicked, this, &GRessources::on_UPDATEButton_clicked);
    connect(ui->pushButtonSort, &QPushButton::clicked, this, &GRessources::on_pushButtonSort_clicked);
    connect(ui->sendMessage, &QPushButton::clicked, this, &GRessources::on_sendMessage_clicked);
    connect(ui->userInput, &QLineEdit::returnPressed, this, &GRessources::on_sendMessage_clicked);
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
}
void GRessources::setupChatUI()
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



void GRessources::on_sendMessage_clicked()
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
}void GRessources::onTableRowSelected(int row, int column)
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

GRessources::~GRessources()
{
    delete ui;
}

// Adding Resources
#include <QPropertyAnimation>
#include <QTimer>
#include <QTableWidgetItem>

void GRessources::on_ADDButton_clicked()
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
void GRessources::on_RefreshButton_clicked()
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
void GRessources::onRowDoubleClicked(const QModelIndex &index)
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
void GRessources::on_UPDATEButton_clicked()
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
void GRessources::on_pushButtonSort_clicked()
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
void GRessources::on_pushButtonSearch_clicked()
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
void GRessources::initializeArduino()
{
    int ret = arduino.connect_arduino();
    if (ret == 0) {
        ui->statusLabel->setText("Arduino connected");
        ui->connectionStatus_4->setText("Connected");
    } else {
        ui->statusLabel->setText("Arduino connection failed");
        ui->connectionStatus_4->setText("Disconnected");
    }
}


void GRessources::onReadRFID()
{
    if(!arduino.getserial()->canReadLine()) return;

    QByteArray data = arduino.getserial()->readLine();
    QString uid = QString(data).trimmed();

    // Validate UID format (adjust regex according to your UID format)
    QRegularExpression uidRegex("^[0-9A-F]{8}$"); // Example for 8-character hex UIDs
    if(!uidRegex.match(uid).hasMatch()) {
        qDebug() << "Invalid UID format:" << uid;
        return;
    }

    static QString lastUID;
    if(uid == lastUID) {
        qDebug() << "Duplicate UID ignored:" << uid;
        return;
    }

    lastUID = uid;
    qDebug() << "Valid UID scanned:" << uid;

    // Process the UID
    ui->rfidUID_4->setText(uid);

    // NEW: Look up supplier information
    QSqlQuery query;
    query.prepare("SELECT NOM FROM FOURNISSEURS1 WHERE ID = :uid");
    query.bindValue(":uid", uid);

    QString supplierName = "Nom inconnu"; // Default value

    if(query.exec() && query.next()) {
        supplierName = query.value(0).toString();
        qDebug() << "Found supplier:" << supplierName;
    } else {
        qDebug() << "Supplier not found or error:" << query.lastError().text();
    }

    // Log the RFID event
    logRFIDEvent(uid);

    // Send data to Arduino for LCD display
    QString currentDate = QDate::currentDate().toString("yyyy-MM-dd");
    arduino.write_to_arduino(currentDate.toUtf8() + "\n");
    arduino.write_to_arduino(supplierName.toUtf8() + "\n");

    updateLCD("UID: " + uid, "Fournisseur: " + supplierName);
}
void GRessources::logRFIDEvent(const QString &uid)
{
    QSqlQuery query;
    query.prepare("INSERT INTO CHANTIER_LIVRAISON (IDCHANTIER, DATE_L) "
                  "VALUES (:id, TO_DATE(:date, 'YYYY-MM-DD'))");
    query.bindValue(":id", uid);
    query.bindValue(":date", QDate::currentDate().toString("yyyy-MM-dd"));

    if(query.exec()) {
        qDebug() << "UID inserted successfully:" << uid;
    } else {
        qDebug() << "Database error:" << query.lastError().text();
    }
}

void GRessources::onSendDataClicked()
{
    QString customMessage = ui->customMessageEdit_4->text();
    if (!customMessage.isEmpty()) {
        arduino.write_to_arduino(customMessage.toUtf8() + "\n");
        updateLCD("Custom Message:", customMessage);
    }
}

void GRessources::updateLCD(const QString &line1, const QString &line2)
{
    ui->lcdLine1_4->setText(line1);
    ui->lcdLine2_4->setText(line2);
    ui->statusLabel->setText("LCD updated");
}



