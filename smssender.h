#ifndef SMSSENDER_H
#define SMSSENDER_H

#include <QCoreApplication>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <iostream>

class SmsSender : public QObject
{
    Q_OBJECT
private:
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

public:
    SmsSender(QObject *parent = nullptr) : QObject(parent) {}

    void sendSms(const QString &to, const QString &message) {
        // Twilio API details
        const QString accountSid = "AC5952034ac39521d7edf9fd7c4feaffab";
        const QString authToken = "35ac5a2b620a4dbcdd05ef393fa06fa3";
        const QString fromNumber = "+13362030052"; // From Twilio phone number

        // Prepare URL and data
        QUrl url(QString("https://api.twilio.com/2010-04-01/Accounts/%1/Messages.json").arg(accountSid));
        QUrlQuery postData;
        postData.addQueryItem("To", to);
        postData.addQueryItem("From", fromNumber);
        postData.addQueryItem("Body", message);

        // Create network manager
       // QNetworkAccessManager *manager = new QNetworkAccessManager(this);

        // Create request
        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

        // Set authentication
        QString credentials = QString("%1:%2").arg(accountSid, authToken);
        QByteArray authData = credentials.toUtf8().toBase64();
        request.setRawHeader("Authorization", "Basic " + authData);

        // Send POST request
        QNetworkReply *reply = manager->post(request, postData.toString(QUrl::FullyEncoded).toUtf8());

        // Handle reply asynchronously
        connect(reply, &QNetworkReply::finished, this, [reply]() {
            if (reply->error() == QNetworkReply::NoError) {
                std::cout << "SMS sent successfully!" << std::endl;
            } else {
                std::cerr << "Error: " << reply->errorString().toStdString() << std::endl;
            }
            reply->deleteLater();
        });
    }
};

#endif // SMSSENDER_H
