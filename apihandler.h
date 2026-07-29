#ifndef APIHANDLER_H
#define APIHANDLER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

class ApiHandler : public QObject
{
    Q_OBJECT
public:
    explicit ApiHandler(QObject *parent = nullptr);
    void sendSMS(const QString &from, const QString &to, const QString &message);

signals:
    void smsSent(bool success, const QString &message);
    void balanceReceived(double balance);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkRequest createRequest(const QString &endpoint);

    QNetworkAccessManager *manager;
    QString apiKey;
    QString baseUrl;
};


#endif // APIHANDLER_H
