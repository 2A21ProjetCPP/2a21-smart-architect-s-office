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

    // Validate inputs: Check for empty fields
    if (type.isEmpty() || prix.isEmpty() || quantite.isEmpty()) {
        QMessageBox::warning(nullptr, "Empty Fields", "Please fill in all the fields!");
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
        {'9', "8"} , {'0', "1"}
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

    // Open the database connection
    Connection c;
    QSqlQuery Query_Insert_Data(c.dbase);
    Query_Insert_Data.prepare("INSERT INTO RESSOURCES (TYPE, QUANTITE, PRIX) VALUES (:TYPE, :QUANTITE, :PRIX)");
    Query_Insert_Data.bindValue(":TYPE", QString(encryptedType));          // Insert encrypted type
    Query_Insert_Data.bindValue(":QUANTITE", transformedQuantite);        // Insert transformed quantity
    Query_Insert_Data.bindValue(":PRIX", transformedPrix);                // Insert transformed price

    if (!Query_Insert_Data.exec()) {
        QMessageBox::critical(nullptr, "Insert Error", "Failed to insert resource: " + Query_Insert_Data.lastError().text());
        c.dbase.close();
        return;
    }

    // Clear UI fields
    ui->lineEditPrix->clear();
    ui->lineEditQuantity->clear();
    ui->lineEditType->clear();

    c.dbase.close();
    QMessageBox::information(nullptr, "Success", "Resource added successfully!");
}
void Ressource::afficher(Ui::GRessources *ui)
{
    // Reverse transformation dictionary for QUANTITE and PRIX
    QMap<QString, QChar> reverseDict = {
                                        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
                                        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
                                        {"8", '9'} , {"1", '0'}
    };

    Connection c;


    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES");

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

            // Debugging decrypted and reversed values
            qDebug() << "ID:" << id << ", Decrypted TYPE:" << decryptedType
                     << ", Original QUANTITE:" << originalQuantite
                     << ", Original PRIX:" << originalPrix;

            // Display values in the UI table
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(id));
            ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedType));     // Show decrypted type
            ui->tableView->setItem(row, 3, new QTableWidgetItem(originalQuantite));  // Show original quantity
            ui->tableView->setItem(row, 2, new QTableWidgetItem(originalPrix));      // Show original price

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
        {"8", '9'} ,  {"1", '0'}
    };

    Connection c;

    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES ORDER BY PRIX ASC");

    if (query.exec()) {
        ui->tableView->setRowCount(0);
        int row = 0;

        while (query.next()) {
            QString id = QString::number(query.value("ID").toInt());
            QString encryptedType = query.value("TYPE").toString();
            QString transformedQuantite = query.value("QUANTITE").toString();
            QString transformedPrix = query.value("PRIX").toString();

            // Decrypt TYPE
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

            // Display values in the table
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(id));
            ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedType));     // Decrypted type
            ui->tableView->setItem(row, 2, new QTableWidgetItem(originalPrix));     // Original price
            ui->tableView->setItem(row, 3, new QTableWidgetItem(originalQuantite)); // Original quantity

            row++;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }

    c.dbase.close();
}

bool Ressource::update(QString newPrice, QString newQuantity, QString newType, QString id)
{
    // Validate inputs: Ensure they are not empty
    if (newPrice.isEmpty() || newQuantity.isEmpty() || newType.isEmpty() || id.isEmpty()) {
        qDebug() << "Validation Error: One or more fields are empty!";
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

    // Prepare and execute the SQL query
    QSqlQuery query;
    query.prepare("UPDATE RESSOURCES SET PRIX = :PRIX, QUANTITE = :QUANTITE, TYPE = :TYPE WHERE ID = :ID");
    query.bindValue(":PRIX", transformedPrix);           // Transformed price
    query.bindValue(":QUANTITE", transformedQuantite);   // Transformed quantity
    query.bindValue(":TYPE", QString(encryptedType));    // Encrypted type
    query.bindValue(":ID", id);                          // Resource ID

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
                                        {"8", '9'} , {"1", '0'}
    };

    // Get the search term from the UI
    QString searchType = ui->lineEditSearch->text().trimmed();

    // Encrypt the search term using Base64
    QByteArray encryptedSearchType = searchType.toUtf8().toBase64();

    // Establish a database connection
    Connection c;

    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES WHERE TYPE = :type");
    query.bindValue(":type", QString(encryptedSearchType)); // Search by encrypted type

    if (query.exec()) {
        ui->tableView->setRowCount(0);
        int row = 0;

        while (query.next()) {
            QString id = QString::number(query.value("ID").toInt());
            QString encryptedType = query.value("TYPE").toString();
            QString transformedQuantite = query.value("QUANTITE").toString();
            QString transformedPrix = query.value("PRIX").toString();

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
                     << ", Original PRIX:" << originalPrix;

            // Display the results in the UI table
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(id));
            ui->tableView->setItem(row, 1, new QTableWidgetItem(decryptedType));
            ui->tableView->setItem(row, 2, new QTableWidgetItem(originalPrix));      // Show original price
            ui->tableView->setItem(row, 3, new QTableWidgetItem(originalQuantite));  // Show original quantity

            row++;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }

    c.dbase.close();
}
void Ressource::generatePDF(Ui::GRessources *ui)
{
    QString fileName = QFileDialog::getSaveFileName(nullptr, "Save PDF", "", "*.pdf");
    if (fileName.isEmpty()) {
        return; // User canceled the save dialog.
    }

    // Initialize the QPdfWriter
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setResolution(300);
    QPainter painter(&pdfWriter);

    int x = 100; // Initial X position
    int y = 100; // Initial Y position
    int rowHeight = 50; // Height of each row in the PDF
    int columnGap = 40; // Gap between columns
    int columnWidth = 150 + columnGap; // Width of each column

    // Add title to the PDF
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(x, y, "List of Resources");
    y += rowHeight;

    // Add column headers
    painter.setFont(QFont("Arial", 12));
    painter.drawText(x, y, "ID");
    painter.drawText(x + columnWidth, y, "Type");
    painter.drawText(x + columnWidth * 2, y, "Quantity");
    painter.drawText(x + columnWidth * 3, y, "Price");
    y += rowHeight;

    // Read data directly from the table and print it
    for (int i = 0; i < ui->tableView->rowCount(); ++i) {
        // Get data from each column in the current row
        QString id = ui->tableView->item(i, 0)->text();             // ID
        QString type = ui->tableView->item(i, 1)->text();           // Type
        QString quantity = ui->tableView->item(i, 2)->text();       // Quantity
        QString price = ui->tableView->item(i, 3)->text();          // Price

        // Add the table data to the PDF
        painter.drawText(x, y, id);
        painter.drawText(x + columnWidth, y, type);
        painter.drawText(x + columnWidth * 2, y, quantity);
        painter.drawText(x + columnWidth * 3, y, price);
        y += rowHeight;

        // Ensure we don't write outside the page boundary
        if (y > pdfWriter.height() - 100) {
            pdfWriter.newPage();
            y = 100;
        }
    }

    // End the painter
    painter.end();

    QMessageBox::information(nullptr, "PDF Created", "The PDF file has been successfully created!");
}

void Ressource::generateStatistics(Ui::GRessources *ui)
{
    // Reverse transformation dictionary for PRIX
    QMap<QString, QChar> reverseDict = {
                                        {"9", '1'}, {"7", '2'}, {"4", '3'}, {"1", '4'},
                                        {"3", '5'}, {"0", '6'}, {"5", '7'}, {"2", '8'},
                                        {"8", '9'} , {"1", '0'}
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
