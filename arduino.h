#ifndef ARDUINO_H
#define ARDUINO_H

#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>

namespace Ui {
class projet;
}

class arduino : public QMainWindow
{
    Q_OBJECT

public:
    explicit arduino(QWidget *parent = nullptr);
    ~arduino();

private slots:
    void readData();

private:
    Ui::projet *ui;
    QSerialPort *serial;
    bool arduino_is_available;
    QString arduino_port_name;
    const quint16 arduino_vendor_id = 0x2341;  // Common Arduino vendor ID
    const quint16 arduino_product_id = 0x0043;  // Common Arduino product ID
};

#endif // ARDUINO_H
