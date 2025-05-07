#ifndef ARDUINO_H
#define ARDUINO_H

#include <QObject>  // Needed for signals/slots
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>
#include <QSqlQuery>

class Arduino : public QObject  // Inherit from QObject
{
    Q_OBJECT  // Enable signals/slots

public:
    explicit Arduino(QObject *parent = nullptr);  // Correct constructor
    int connect_arduino();                        // Connect to Arduino
    int close_arduino();
    QByteArray read_from_arduino1();        // Close connection
    void write_to_arduino(QByteArray);
    bool write_to_arduino1(QByteArray d);        // Send data to Arduino
    QByteArray read_from_arduino();               // Read data from Arduino
    QSerialPort* getserial();                     // Accessor for serial
    QString getarduino_port_name();               // Get port name
    bool checkID(QString id);                     // Check ID from database

signals:
    void accessGranted();  // Emitted if ID is valid
    void accessDenied();   // Emitted if ID is invalid
    void dataReceived(const QString &data);

private:
    QSerialPort *serial;                         // Serial port object
    static const quint16 arduino_uno_vendor_id = 9025;
    static const quint16 arduino_uno_producy_id = 67;
    QString arduino_port_name;                   // Port name
    bool arduino_is_available;                   // Is Arduino connected
    QByteArray data;                             // Data from Arduino
    QSqlQuery check;                             // Query object for DB
    bool checkEmployeeCode(const QString &code); // Private code checker
    QByteArray serialBuffer;                     // Buffer for serial input
};

#endif // ARDUINO_H
