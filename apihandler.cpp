#include "apihandler.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QEventLoop>
#include <QByteArray>
#include <QUrl>
#include <QSettings>

ApiHandler::ApiHandler(QObject *parent) : QObject(parent)
{
    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished, this, &ApiHandler::onReplyFinished);

    QSettings settings("config.ini", QSettings::IniFormat);
    apiKey = settings.value("Infobip/apiKey").toString();
    baseUrl = settings.value("Infobip/baseUrl", "https://lqepxd.api.infobip.com").toString();
}

QNetworkRequest ApiHandler::createRequest(const QString &endpoint)
{
    QNetworkRequest request;
    request.setUrl(QUrl(baseUrl + endpoint));
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Authorization", QString("App %1").arg(apiKey).toUtf8());
    return request;
}

void ApiHandler::sendSMS(const QString &to, const QString &from, const QString &message)
{
    QNetworkRequest request;
    request.setUrl(QUrl(baseUrl + "/sms/2/text/advanced"));
    request.setRawHeader("Authorization", ("App " + apiKey).toUtf8());
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");

    QJsonObject messageObject;
    messageObject["from"] = from;
    messageObject["text"] = message;

    QJsonArray destinationsArray;
    QJsonObject destinationObject;
    destinationObject["to"] = to;
    destinationsArray.append(destinationObject);
    messageObject["destinations"] = destinationsArray;

    QJsonObject payload;
    payload["messages"] = QJsonArray{messageObject};
    QByteArray data = QJsonDocument(payload).toJson();

    QNetworkAccessManager *requestManager = new QNetworkAccessManager(this);
    QNetworkReply *reply = requestManager->post(request, data);

    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "Erreur lors de l'envoi du SMS:" << reply->errorString();
    } else {
        qDebug() << "Réponse API:" << reply->readAll();
    }

    reply->deleteLater();
}

void ApiHandler::onReplyFinished(QNetworkReply *reply)
{
    QByteArray response = reply->readAll();
    QJsonDocument jsonResponse = QJsonDocument::fromJson(response);

    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "API Error:" << reply->errorString();
        emit smsSent(false, reply->errorString());
    } else {
        qDebug() << "Réponse Infobip:" << jsonResponse.toJson(QJsonDocument::Indented);
        emit smsSent(true, "SMS envoyé avec succès");
    }

    reply->deleteLater();
}
