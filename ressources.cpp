#include "ressources.h"
#include"connection.h"
#include "gressources.h"
#include <ui_gressources.h>
#include<QMessageBox>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QTableWidgetItem>
#include <QSqlQuery>
#include <QSqlError>
#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QChartView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QCryptographicHash>
#include <QByteArray>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QTableWidget>
#include <QTableWidgetItem>


void Ressource::setPrix(int x)
{
    Prix=x;
}

void Ressource::setQuantity(int x)
{
    Quantity=x;
}
void Ressource::setType(std::string t)
{
    Type=t;
}
std::string Ressource::getType()
{
    return Type;
}
int Ressource::getID()
{
    return ID;
}
int Ressource::getPrix()
{
    return Prix;
}
int Ressource::getQuantity()
{
    return Quantity;
}
bool Ressource::supprimer(QString ID)
{
    QSqlQuery query;
    query.prepare("DELETE FROM RESSOURCES WHERE ID = :id");
    query.bindValue(":id", ID);

    if (!query.exec()) {
        qDebug() << "Delete error:" << query.lastError().text();
        return false;
    }
    return true;
}
void Ressource::ajout(Ui::GRessources *ui)
{
    // Retrieve values from UI
    QString type = ui->lineEditType->text();
    QString prix = ui->lineEditPrix->text();
    QString quantite = ui->lineEditQuantity->text();
    QString idFournisseur = ui->lineEditIDf->text(); // Retrieve IDFOURNISSEUR from the new lineEdit field

    // Validate inputs: Check for empty fields
    if (type.isEmpty() || prix.isEmpty() || quantite.isEmpty() || idFournisseur.isEmpty()) {
        QMessageBox::warning(nullptr, "Empty Fields", "Please fill in all the fields, including IDFOURNISSEUR!");
        return;
    }

    // Validate `PRIX` and `QUANTITE`: Ensure numeric values
    bool isPrixNumeric, isQuantiteNumeric;
    double prixValue = prix.toDouble(&isPrixNumeric);
    int quantiteValue = quantite.toInt(&isQuantiteNumeric);

    if (!isPrixNumeric || prixValue <= 0) {
        QMessageBox::warning(nullptr, "Invalid Price", "Price must be a positive number!");
        return;
    }

    if (!isQuantiteNumeric || quantiteValue <= 0) {
        QMessageBox::warning(nullptr, "Invalid Quantity", "Quantity must be a positive integer!");
        return;
    }

    // Encrypt TYPE using Base64
    QByteArray encryptedType = type.toUtf8().toBase64();

    // Transformation dictionary for QUANTITE and PRIX
    QMap<QChar, QString> transformationDict = {
        {'1', "9"}, {'2', "7"}, {'3', "4"}, {'4', "1"},
        {'5', "3"}, {'6', "0"}, {'7', "5"}, {'8', "2"},
        {'9', "8"}, {'0', "1"}
    };

    // Transform PRIX and QUANTITE
    QString transformedPrix;
    for (QChar digit : prix) {
        if (transformationDict.contains(digit)) {
            transformedPrix += transformationDict[digit];
        } else {
            QMessageBox::warning(nullptr, "Invalid Characters", "Price contains invalid characters!");
            return;
        }
    }

    QString transformedQuantite;
    for (QChar digit : quantite) {
        if (transformationDict.contains(digit)) {
            transformedQuantite += transformationDict[digit];
        } else {
            QMessageBox::warning(nullptr, "Invalid Characters", "Quantity contains invalid characters!");
            return;
        }
    }

    // Debugging transformed and encrypted values
    qDebug() << "Encrypted TYPE:" << encryptedType;
    qDebug() << "Original PRIX:" << prix << ", Transformed PRIX:" << transformedPrix;
    qDebug() << "Original QUANTITE:" << quantite << ", Transformed QUANTITE:" << transformedQuantite;
    qDebug() << "IDFOURNISSEUR:" << idFournisseur;

    // Open the database connection
    Connection c;
    QSqlQuery Query_Insert_Data(c.dbase);
    Query_Insert_Data.prepare("INSERT INTO RESSOURCES (TYPE, QUANTITE, PRIX, IDFOURNISSEURS) VALUES (:TYPE, :QUANTITE, :PRIX, :IDFOURNISSEURS)");
    Query_Insert_Data.bindValue(":TYPE", QString(encryptedType));          // Insert encrypted type
    Query_Insert_Data.bindValue(":QUANTITE", transformedQuantite);        // Insert transformed quantity
    Query_Insert_Data.bindValue(":PRIX", transformedPrix);                // Insert transformed price
    Query_Insert_Data.bindValue(":IDFOURNISSEURS", idFournisseur);        // Insert plain IDFOURNISSEUR

    if (!Query_Insert_Data.exec()) {
        QMessageBox::critical(nullptr, "Insert Error", "Failed to insert resource: " + Query_Insert_Data.lastError().text());
        c.dbase.close();
        return;
    }

    // Clear UI fields
    ui->lineEditPrix->clear();
    ui->lineEditQuantity->clear();
    ui->lineEditType->clear();
    ui->lineEditIDf->clear(); // Clear the IDFOURNISSEUR field

    c.dbase.close();
}
void Ressource::afficher(Ui::GRessources *ui)
{
    // Reverse transformation dictionary for QUANTITE and PRIX
    QMap<QString, QChar> reverseDict = {
        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
        {"8", '9'}, {"6", '0'} // Corrected to ensure unique reverse mapping
    };

    Connection c;

    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX, IDFOURNISSEURS FROM RESSOURCES"); // Added: IDFOURNISSEURS column

    if (query.exec()) {
        ui->tableView->setRowCount(0);
        int row = 0;

        while (query.next()) {
            // Decrypt TYPE
            QString id = QString::number(query.value("ID").toInt());
            QString decryptedType = QByteArray::fromBase64(query.value("TYPE").toByteArray());

            // Reverse transformation for QUANTITE
            QString transformedQuantite = query.value("QUANTITE").toString();
            QString originalQuantite;
            QString buffer;
            for (QChar ch : transformedQuantite) {
                buffer += ch;
                if (reverseDict.contains(buffer)) {
                    originalQuantite += reverseDict[buffer];
                    buffer.clear();
                }
            }

            // Reverse transformation for PRIX
            QString transformedPrix = query.value("PRIX").toString();
            QString originalPrix;
            buffer.clear();
            for (QChar ch : transformedPrix) {
                buffer += ch;
                if (reverseDict.contains(buffer)) {
                    originalPrix += reverseDict[buffer];
                    buffer.clear();
                }
            }

            // Retrieve IDFOURNISSEUR
            QString idFournisseur = query.value("IDFOURNISSEURS").toString(); // Added: Fetch IDFOURNISSEUR

            // Debugging decrypted and reversed values
            qDebug() << "ID:" << id << ", Decrypted TYPE:" << decryptedType
                     << ", Original QUANTITE:" << originalQuantite
                     << ", Original PRIX:" << originalPrix
                     << ", IDFOURNISSEUR:" << idFournisseur;

            // Display values in the UI table
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(id));                // Display ID
            ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedType));     // Display decrypted TYPE
            ui->tableView->setItem(row, 2, new QTableWidgetItem(originalPrix));      // Display original PRIX
            ui->tableView->setItem(row, 3, new QTableWidgetItem(originalQuantite));  // Display original QUANTITE
            ui->tableView->setItem(row, 4, new QTableWidgetItem(idFournisseur));     // Added: Display IDFOURNISSEUR

            row++;
        }
    }

    c.dbase.close();
}
void Ressource::tri(Ui::GRessources *ui)
{
    // Reverse transformation dictionary
    QMap<QString, QChar> reverseDict = {
        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
        {"8", '9'}, {"6", '0'} // Corrected to ensure unique reverse mapping
    };


    Connection c; // Database connection instance

    QSqlQuery query(c.dbase);

    // Query to fetch all data without sorting
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX, IDFOURNISSEURS FROM RESSOURCES"); // Include IDFOURNISSEURS in query

    if (!query.exec()) {
        qDebug() << "SQL Query Failed:" << query.lastError().text();
        return;
    }

    qDebug() << "SQL Query Executed Successfully.";

    // Store decrypted rows temporarily for sorting
    struct DecryptedRow {
        QString id;
        QString decryptedType;
        double originalPrice;     // For numeric sorting
        QString originalQuantity;
        QString idFournisseur;   // Added: IDFOURNISSEUR field
    };

    QVector<DecryptedRow> decryptedRows;

    while (query.next()) {
        // Fetch encrypted values from the query results
        QString id = QString::number(query.value("ID").toInt());
        QString encryptedType = query.value("TYPE").toString();
        QString transformedQuantity = query.value("QUANTITE").toString();
        QString transformedPrice = query.value("PRIX").toString();
        QString idFournisseur = query.value("IDFOURNISSEURS").toString(); // Fetch IDFOURNISSEUR

        // Step 1: Decrypt TYPE (Base64 decoding)
        QString decryptedType = QByteArray::fromBase64(encryptedType.toUtf8());
        qDebug() << "Decrypted Type:" << decryptedType;

        // Step 2: Reverse transformation for QUANTITE
        QString originalQuantity;
        QString buffer;
        for (QChar ch : transformedQuantity) {
            buffer += ch;
            if (reverseDict.contains(buffer)) {
                originalQuantity += reverseDict[buffer];
                buffer.clear();
            }
        }
        qDebug() << "Original Quantity:" << originalQuantity;

        // Step 3: Reverse transformation for PRIX
        QString originalPriceString;
        buffer.clear(); // Reset buffer for PRIX transformation
        for (QChar ch : transformedPrice) {
            buffer += ch;
            if (reverseDict.contains(buffer)) {
                originalPriceString += reverseDict[buffer];
                buffer.clear();
            }
        }

        // Convert originalPriceString to double for sorting
        double originalPrice = originalPriceString.toDouble();
        qDebug() << "Original Price:" << originalPrice;

        // Add decrypted row to the vector
        decryptedRows.append({id, decryptedType, originalPrice, originalQuantity, idFournisseur});
    }

    // Step 4: Sort decrypted rows by originalPrice in ascending order
    std::sort(decryptedRows.begin(), decryptedRows.end(), [](const DecryptedRow &a, const DecryptedRow &b) {
        return a.originalPrice < b.originalPrice; // Numeric sorting
    });

    // Step 5: Populate the table with sorted, decrypted values
    ui->tableView->setRowCount(0); // Clear the table
    int row = 0;

    for (const DecryptedRow &decryptedRow : decryptedRows) {
        ui->tableView->insertRow(row);
        ui->tableView->setItem(row, 0, new QTableWidgetItem(decryptedRow.id));               // ID
        ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedRow.decryptedType));    // Decrypted Type
        ui->tableView->setItem(row, 2, new QTableWidgetItem(QString::number(decryptedRow.originalPrice, 'f', 2))); // Original Price
        ui->tableView->setItem(row, 3, new QTableWidgetItem(decryptedRow.originalQuantity)); // Original Quantity
        ui->tableView->setItem(row, 4, new QTableWidgetItem(decryptedRow.idFournisseur));    // Added: IDFOURNISSEUR

        row++;
    }

    c.dbase.close(); // Close the database connection
}
bool Ressource::update(QString newPrice, QString newQuantity, QString newType, QString id, QString newIDFournisseur)
{
    // Validate inputs: Ensure they are not empty
    if (newPrice.isEmpty() || newQuantity.isEmpty() || newType.isEmpty() || id.isEmpty() || newIDFournisseur.isEmpty()) {
        qDebug() << "Validation Error: One or more fields are empty, including IDFOURNISSEUR!";
        return false;
    }

    // Validate `newPrice` and `newQuantity`: Ensure numeric values
    bool isPrixNumeric, isQuantiteNumeric;
    double prixValue = newPrice.toDouble(&isPrixNumeric);
    int quantiteValue = newQuantity.toInt(&isQuantiteNumeric);

    if (!isPrixNumeric || prixValue <= 0) {
        qDebug() << "Validation Error: Price must be a positive number!";
        return false;
    }

    if (!isQuantiteNumeric || quantiteValue <= 0) {
        qDebug() << "Validation Error: Quantity must be a positive integer!";
        return false;
    }

    // Encrypt `TYPE` using Base64
    QByteArray encryptedType = newType.toUtf8().toBase64();

    // Transformation dictionary for `PRIX` and `QUANTITE`
    QMap<QChar, QString> transformationDict = {
        {'1', "9"}, {'2', "7"}, {'3', "4"}, {'4', "1"},
        {'5', "3"}, {'6', "0"}, {'7', "5"}, {'8', "2"},
        {'9', "8"}, {'0', "1"}
    };

    // Transform `PRIX`
    QString transformedPrix;
    for (QChar digit : newPrice) {
        if (transformationDict.contains(digit)) {
            transformedPrix += transformationDict[digit];
        } else {
            qDebug() << "Transformation Error: Price contains invalid characters!";
            return false;
        }
    }

    // Transform `QUANTITE`
    QString transformedQuantite;
    for (QChar digit : newQuantity) {
        if (transformationDict.contains(digit)) {
            transformedQuantite += transformationDict[digit];
        } else {
            qDebug() << "Transformation Error: Quantity contains invalid characters!";
            return false;
        }
    }

    // Debugging transformed and encrypted values
    qDebug() << "Encrypted TYPE:" << encryptedType;
    qDebug() << "Original PRIX:" << newPrice << ", Transformed PRIX:" << transformedPrix;
    qDebug() << "Original QUANTITE:" << newQuantity << ", Transformed QUANTITE:" << transformedQuantite;
    qDebug() << "IDFOURNISSEUR:" << newIDFournisseur;

    // Prepare and execute the SQL query
    QSqlQuery query;
    query.prepare("UPDATE RESSOURCES SET PRIX = :PRIX, QUANTITE = :QUANTITE, TYPE = :TYPE, IDFOURNISSEURS = :IDFOURNISSEURS WHERE ID = :ID");
    query.bindValue(":PRIX", transformedPrix);              // Transformed price
    query.bindValue(":QUANTITE", transformedQuantite);      // Transformed quantity
    query.bindValue(":TYPE", QString(encryptedType));       // Encrypted type
    query.bindValue(":IDFOURNISSEURS", newIDFournisseur);   // New IDFOURNISSEUR
    query.bindValue(":ID", id);                             // Resource ID

    // Execute the query and check for errors
    if (!query.exec()) {
        qDebug() << "Update Error:" << query.lastError().text();
        return false;
    }

    qDebug() << "Update successful for ID:" << id;
    return true; // Successfully updated
}
void Ressource::search(Ui::GRessources *ui)
{
    // Transformation dictionary for reversing transformations
    QMap<QString, QChar> reverseDict = {
        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
        {"8", '9'}, {"6", '0'} // Corrected to ensure unique reverse mapping
    };

    // Get the search term from the UI
    QString searchType = ui->lineEditSearch->text().trimmed();

    // Encrypt the search term using Base64
    QByteArray encryptedSearchType = searchType.toUtf8().toBase64();

    // Establish a database connection
    Connection c;

    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX, IDFOURNISSEURS FROM RESSOURCES WHERE TYPE = :type"); // Include IDFOURNISSEURS in query
    query.bindValue(":type", QString(encryptedSearchType)); // Search by encrypted type

    if (query.exec()) {
        ui->tableView->setRowCount(0);
        int row = 0;

        while (query.next()) {
            QString id = QString::number(query.value("ID").toInt());
            QString encryptedType = query.value("TYPE").toString();
            QString transformedQuantite = query.value("QUANTITE").toString();
            QString transformedPrix = query.value("PRIX").toString();
            QString idFournisseur = query.value("IDFOURNISSEURS").toString(); // Fetch IDFOURNISSEUR

            // Decrypt the TYPE field
            QString decryptedType = QByteArray::fromBase64(encryptedType.toUtf8());

            // Reverse transformation for QUANTITE
            QString originalQuantite;
            QString buffer;
            for (QChar ch : transformedQuantite) {
                buffer += ch;
                if (reverseDict.contains(buffer)) {
                    originalQuantite += reverseDict[buffer];
                    buffer.clear();
                }
            }

            // Reverse transformation for PRIX
            QString originalPrix;
            buffer.clear();
            for (QChar ch : transformedPrix) {
                buffer += ch;
                if (reverseDict.contains(buffer)) {
                    originalPrix += reverseDict[buffer];
                    buffer.clear();
                }
            }

            // Debugging reversed and decrypted values
            qDebug() << "ID:" << id << ", Decrypted TYPE:" << decryptedType
                     << ", Original QUANTITE:" << originalQuantite
                     << ", Original PRIX:" << originalPrix
                     << ", IDFOURNISSEUR:" << idFournisseur;

            // Display the results in the UI table
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(id));                // Show ID
            ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedType));     // Show decrypted TYPE
            ui->tableView->setItem(row, 2, new QTableWidgetItem(originalPrix));      // Show original PRIX
            ui->tableView->setItem(row, 3, new QTableWidgetItem(originalQuantite));  // Show original QUANTITE
            ui->tableView->setItem(row, 4, new QTableWidgetItem(idFournisseur));     // Added: Show IDFOURNISSEUR

            row++;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }

    c.dbase.close();
}
void Ressource::generatePDF(Ui::GRessources *ui)
{
    // Step 1: Prompt user to choose save location
    QString filePath = QFileDialog::getSaveFileName(nullptr, "Save PDF", "resources", "PDF Files (*.pdf)");
    if (filePath.isEmpty()) return;

    // Set up PDF writer with A4 page size and high resolution
    QPdfWriter pdfWriter(filePath);
    pdfWriter.setPageSize(QPageSize::A4);
    pdfWriter.setResolution(300);

    QPainter painter(&pdfWriter);
    painter.setFont(QFont("Arial", 12));

    // **Define layout parameters**
    int margin = 50;
    int titleHeight = 100;
    int extraSpacing = 80;
    int startX = margin;
    int startY = margin + titleHeight + extraSpacing;
    int tableWidth = pdfWriter.width() - 2 * margin;
    int rowHeight = 70;
    int numColumns = ui->tableView->columnCount() - 2; // Exclude first and last columns
    int colWidth = tableWidth / numColumns; // Adjust column width based on remaining columns

    // **Draw Title**
    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(QRect(margin, margin, tableWidth, titleHeight), Qt::AlignCenter, "RESOURCE LIST");

    // Step 2: Check if tableWidget has data
    if (ui->tableView->rowCount() == 0 || ui->tableView->columnCount() < 2) { // Ensure valid table structure
        QMessageBox::warning(nullptr, "Export Failed", "No data available in the table.");
        return;
    }

    // **Draw Table Headers**
    painter.setPen(Qt::black);
    painter.setBrush(QColor(255, 180, 62)); // Header background color
    painter.setFont(QFont("Arial", 14, QFont::Medium));

    for (int col = 1; col < ui->tableView->columnCount() - 1; ++col) { // Exclude first and last columns
        QRect rect(startX + (col - 1) * colWidth, startY, colWidth, rowHeight); // Adjust position
        painter.drawRect(rect);
        painter.setPen(Qt::white); // White text on colored header
        painter.drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, ui->tableView->horizontalHeaderItem(col)->text().toUpper());
        painter.setPen(Qt::black); // Reset pen for data
    }

    // Step 3: Draw Table Rows
    startY += rowHeight; // Move below the headers
    painter.setFont(QFont("Arial", 12)); // Font for table content

    for (int row = 0; row < ui->tableView->rowCount(); ++row) {
        painter.setBrush(row % 2 == 0 ? QColor(220, 220, 220) : QColor(255, 255, 255)); // Alternating row colors

        for (int col = 1; col < ui->tableView->columnCount() - 1; ++col) { // Exclude first and last columns
            QRect rect(startX + (col - 1) * colWidth, startY + row * rowHeight, colWidth, rowHeight); // Adjust position
            painter.drawRect(rect);
            QString cellText = ui->tableView->item(row, col) ? ui->tableView->item(row, col)->text() : ""; // Get cell text
            painter.drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter | Qt::TextWordWrap, cellText);
        }
    }

    // End the painting process and notify the user
    painter.end();
    QMessageBox::information(nullptr, "Success", "PDF Exported Successfully!");
}
void Ressource::generateStatistics(Ui::GRessources *ui)
{
    // Reverse transformation dictionary for PRIX
    QMap<QString, QChar> reverseDict = {
        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
        {"8", '9'}, {"6", '0'} // Corrected to ensure unique reverse mapping
    };

    // Counters for price ranges
    int range_1_24 = 0, range_25_50 = 0, range_51_75 = 0, range_76_100 = 0, range_101_plus = 0;

    // Database connection and query
    Connection c;
    QSqlQuery query(c.dbase);
    query.exec("SELECT PRIX FROM RESSOURCES");

    while (query.next()) {
        QString transformedPrix = query.value(0).toString();
        QString originalPrix;
        QString buffer;

        // Reverse transformation for PRIX
        for (QChar ch : transformedPrix) {
            buffer += ch;
            if (reverseDict.contains(buffer)) {
                originalPrix += reverseDict[buffer];
                buffer.clear();
            }
        }

        int price = originalPrix.toInt(); // Convert to integer after reversing transformation

        // Categorize price ranges
        if (price >= 1 && price <= 24)
            range_1_24++;
        else if (price >= 25 && price <= 50)
            range_25_50++;
        else if (price >= 51 && price <= 75)
            range_51_75++;
        else if (price >= 76 && price <= 100)
            range_76_100++;
        else if (price > 100)
            range_101_plus++;
    }

    c.dbase.close();

    // Create the pie chart
    QPieSeries *series = new QPieSeries();
    series->append("1-24", range_1_24);
    series->append("25-50", range_25_50);
    series->append("51-75", range_51_75);
    series->append("76-100", range_76_100);
    series->append("101+", range_101_plus);

    // Set custom colors for slices
    QPieSlice *slice1 = series->slices().at(0); // First slice (1-24)
    slice1->setColor(Qt::blue);

    QPieSlice *slice2 = series->slices().at(1); // Second slice (25-50)
    slice2->setColor(Qt::red);

    QPieSlice *slice3 = series->slices().at(2); // Third slice (51-75)
    slice3->setColor(Qt::yellow);

    QPieSlice *slice4 = series->slices().at(3); // Fourth slice (76-100)
    slice4->setColor(QColorConstants::Svg::darkorange);

    QPieSlice *slice5 = series->slices().at(4); // Fifth slice (101+)
    slice5->setColor(Qt::green);

    // Customize text font and size
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Product Price Distribution");
    QFont titleFont("Arial", 16, QFont::Bold); // Font name, size, weight
    chart->setTitleFont(titleFont);

    // Add animation to the chart
    chart->setAnimationOptions(QChart::SeriesAnimations); // Adds series animation

    // Create the chart view
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Clear previous content and add chart to the frame
    QLayout *layout = ui->frameStatistics->layout();
    if (!layout) {
        layout = new QVBoxLayout(ui->frameStatistics);
        ui->frameStatistics->setLayout(layout);
    } else {
        QLayoutItem *item;
        while ((item = layout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
    }
    layout->addWidget(chartView);
}
