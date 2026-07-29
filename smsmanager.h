#ifndef SMSMANAGER_H
#define SMSMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

class SMSManager : public QObject
{
    Q_OBJECT
public:
    explicit SMSManager(QObject *parent = nullptr);

    void configure(const QString& apiKey, const QString& senderId, const QString& apiUrl);
    void sendSMS(const QString& phoneNumber, const QString& message);
    QString generatePaymentReminder(const QString& name, const QDate& dueDate, double amount);
    QString generateContractAlert(const QString& name, const QDate& endDate);

signals:
    void smsSent(bool success, const QString& message);

private:
    QString m_apiKey;
    QString m_senderId;
    QString m_apiUrl;
    QNetworkAccessManager *m_networkManager;
    QString m_accountSid;
    QString m_authToken;
    QString m_twilioPhoneNumber;
     QNetworkAccessManager m_network;
    QString m_sid;
    QString m_fromNumber;
};

#endif // SMSMANAGER_H
