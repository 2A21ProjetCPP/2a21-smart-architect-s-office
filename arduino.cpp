#include "arduino.h"
#include "ui_projet.h"
#include <QMessageBox>
#include <QDebug>
#include <QSerialPortInfo>
#include <QRegularExpression>

arduino::arduino(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::projet),
    serial(new QSerialPort(this)),
    arduino_is_available(false)
{
    ui->setupUi(this);

    // Configuration de l'interface
    setWindowTitle("Serial Monitor");
    resize(400, 250);

    // Style des éléments UI
    ui->labelTemperature->setStyleSheet("font-size: 14px; margin-left: 20px;");
    ui->labelHumidity->setStyleSheet("font-size: 14px; margin-left: 20px;");
    ui->labelStatus->setStyleSheet("font-size: 14px; font-style: italic;");

    // Initialisation des labels
    ui->labelHumidity->setText("- Humidité: -- %");
    ui->labelTemperature->setText("- Température: -- °C");
    ui->labelStatus->setText("En attente de données...");

    // Recherche de l'Arduino
    qDebug() << "Recherche d'Arduino...";
    foreach (const QSerialPortInfo &serialPortInfo, QSerialPortInfo::availablePorts()) {
        qDebug() << "Port trouvé:" << serialPortInfo.portName();
        qDebug() << "Vendor ID:" << serialPortInfo.vendorIdentifier();
        qDebug() << "Product ID:" << serialPortInfo.productIdentifier();

        if (serialPortInfo.hasVendorIdentifier() && serialPortInfo.hasProductIdentifier()) {
            if ((serialPortInfo.vendorIdentifier() == arduino_vendor_id) &&
                (serialPortInfo.productIdentifier() == arduino_product_id)) {
                arduino_port_name = serialPortInfo.portName();
                arduino_is_available = true;
                qDebug() << "Arduino trouvé sur le port:" << arduino_port_name;
            }
        }
    }

    // Configuration de la connexion série
    if (arduino_is_available) {
        serial->setPortName(arduino_port_name);
        if (!serial->open(QSerialPort::ReadWrite)) {
            QMessageBox::warning(this, "Erreur", "Impossible d'ouvrir le port série!");
            qDebug() << "Erreur d'ouverture du port série";
            return;
        }
        serial->setBaudRate(QSerialPort::Baud9600);
        serial->setDataBits(QSerialPort::Data8);
        serial->setParity(QSerialPort::NoParity);
        serial->setStopBits(QSerialPort::OneStop);
        serial->setFlowControl(QSerialPort::NoFlowControl);

        connect(serial, &QSerialPort::readyRead, this, &arduino::readData);
        qDebug() << "Connexion série établie avec succès";
    } else {
        QMessageBox::warning(this, "Erreur de port", "Arduino non trouvé!");
        qDebug() << "Aucun Arduino détecté";
    }
}

arduino::~arduino()
{
    if (serial->isOpen()) {
        serial->close();
        qDebug() << "Port série fermé";
    }
    delete ui;
}

void arduino::readData()
{
    static QByteArray dataBuffer;
    dataBuffer.append(serial->readAll());

    while (dataBuffer.contains('\n')) {
        int lineEnd = dataBuffer.indexOf('\n');
        QByteArray line = dataBuffer.left(lineEnd).trimmed();
        dataBuffer.remove(0, lineEnd + 1);

        QString data = QString::fromUtf8(line);
        qDebug() << "Données brutes reçues:" << data;

        // Parsing plus robuste avec expressions régulières
        QRegularExpression humRegex("Humidité:\\s*(\\d+\\.?\\d*)");
        QRegularExpression tempRegex("Température:\\s*(\\d+\\.?\\d*)");

        QRegularExpressionMatch humMatch = humRegex.match(data);
        QRegularExpressionMatch tempMatch = tempRegex.match(data);

        if (humMatch.hasMatch() && tempMatch.hasMatch()) {
            bool ok1, ok2;
            float humidity = humMatch.captured(1).toFloat(&ok1);
            float temperature = tempMatch.captured(1).toFloat(&ok2);

            if (ok1 && ok2) {
                qDebug() << "Données parsées - Humidité:" << humidity << "Température:" << temperature;

                // Mise à jour de l'interface dans le thread principal
                QMetaObject::invokeMethod(this, [this, humidity, temperature]() {
                    ui->labelHumidity->setText(QString("- Humidité: %1 %").arg(humidity, 0, 'f', 2));
                    ui->labelTemperature->setText(QString("- Température: %1 °C").arg(temperature, 0, 'f', 2));

                    if (temperature > 30.0) {
                        ui->labelStatus->setText("Projet en pause (Trop chaud)");
                        ui->labelStatus->setStyleSheet("color: red;");
                    } else {
                        ui->labelStatus->setText("Projet en marche");
                        ui->labelStatus->setStyleSheet("color: green;");
                    }
                }, Qt::QueuedConnection);
            }
        } else {
            qDebug() << "Format de données non reconnu";
        }

    }
}
