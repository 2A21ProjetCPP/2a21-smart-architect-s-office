#include "arduino.h"

Arduino::Arduino(QObject *parent)
    : QObject(parent),
    serial(new QSerialPort),
    arduino_port_name(""),
    arduino_is_available(false),
    data(""){}

QString Arduino::getarduino_port_name()
{
    return arduino_port_name;
}

QSerialPort *Arduino::getserial()
{
    return serial;
}

int Arduino::connect_arduino()
{   // recherche du port sur lequel la carte arduino identifée par  arduino_uno_vendor_id
    // est connectée
    foreach (const QSerialPortInfo &serial_port_info, QSerialPortInfo::availablePorts()){
        if(serial_port_info.hasVendorIdentifier() && serial_port_info.hasProductIdentifier()){
            if(serial_port_info.vendorIdentifier() == arduino_uno_vendor_id && serial_port_info.productIdentifier()
                                                                                    == arduino_uno_producy_id) {
                arduino_is_available = true;
                arduino_port_name=serial_port_info.portName();
            } } }
    qDebug() << "arduino_port_name is :" << arduino_port_name;
    if(arduino_is_available){ // configuration de la communication ( débit...)
        serial->setPortName(arduino_port_name);
        if(serial->open(QSerialPort::ReadWrite)){
            serial->setBaudRate(QSerialPort::Baud9600); // débit : 9600 bits/s
            serial->setDataBits(QSerialPort::Data8); //Longueur des données : 8 bits,
            serial->setParity(QSerialPort::NoParity); //1 bit de parité optionnel
            serial->setStopBits(QSerialPort::OneStop); //Nombre de bits de stop : 1
            serial->setFlowControl(QSerialPort::NoFlowControl);
            return 0;
        }
        return 1;
    }
    return -1;
}

int Arduino::close_arduino()

{

    if(serial->isOpen()){
        serial->close();
        return 0;
    }
    return 1;


}

QByteArray Arduino::read_from_arduino1()
{
    if(serial->isReadable()) {
        data = serial->readAll();
        return data;
    }
    return QByteArray();
}
QByteArray Arduino::read_from_arduino()
{
    if (serial->isReadable()) {
        QByteArray newData = serial->readAll();
        serialBuffer.append(newData);

        // Check if we've received a complete message (ending with newline)
        if (serialBuffer.contains('\n')) {
            // Convert the buffer to a QString, trimming the newline
            QString data = QString::fromUtf8(serialBuffer).trimmed();

            // Clear the buffer for the next read
            serialBuffer.clear();

            // Emit the dataReceived signal to notify the receiver (Gemployee)
            if (!data.isEmpty()) {
                emit dataReceived(data);
            }
        }
    }
    return QByteArray();  // Return an empty QByteArray (optional, depending on your logic)
}



void Arduino::write_to_arduino(QByteArray d)
{
    if (serial->isWritable()) {
        serial->write(d);  // envoyer des donnés vers Arduino
        qDebug() << "Sending to Arduino:" << d;
    } else {
        qDebug() << "Couldn't write to serial!";
    }
}

bool Arduino::write_to_arduino1(QByteArray d)
{
    if(serial->isWritable()) {
        qint64 bytesWritten = serial->write(d);
        if(bytesWritten == -1) {
            qDebug() << "Write error:" << serial->errorString();
            return false;
        }
        return serial->waitForBytesWritten(1000);
    }
    qDebug() << "Serial port not writable";
    return false;
}


bool Arduino::checkID(QString id)
{
    QSqlQuery check;
    check.prepare("SELECT ID FROM PROJETARCHI.EMPLOYEE WHERE ID = :id");
    check.bindValue(":id", id);

    if (check.exec()) {
        if (check.next()) {
            return true;
        }
    }
    return false;
}
bool Arduino::checkEmployeeCode(const QString &code)
{
    QSqlQuery query;

    query.prepare("SELECT * FROM employee WHERE id = :code");
    query.bindValue(":code", code);

    if (query.exec() && query.next()) {
        return true;
    }

    return false;
}
