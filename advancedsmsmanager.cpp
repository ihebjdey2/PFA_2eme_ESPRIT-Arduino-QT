#include "advancedsmsmanager.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

AdvancedSMSManager::AdvancedSMSManager(QObject *parent)
    : QObject(parent), m_apiHandler(nullptr)
{
    // Initialisation de la base de données
    initDatabase();
}

bool AdvancedSMSManager::configure(const QString &apiKey, const QString &senderName, const QString &apiUrl)
{
    m_apiKey = apiKey;
    m_senderName = senderName;
    m_apiUrl = apiUrl;

    if (m_apiHandler) {
        delete m_apiHandler;
    }
    m_apiHandler = new ApiHandler(this);

    return !apiKey.isEmpty() && !senderName.isEmpty() && !apiUrl.isEmpty();
}
void AdvancedSMSManager::checkScheduledSMS()
{
    QSqlQuery query("SELECT * FROM scheduled_sms WHERE send_time <= datetime('now') AND status = 'pending'", m_db);
    while (query.next()) {
        QString phone = query.value("phone").toString();
        QString message = query.value("message").toString();
        SMSType type = static_cast<SMSType>(query.value("type").toInt());

        sendDirectSMS(phone, message, type);

        QSqlQuery update(m_db);
        update.prepare("UPDATE scheduled_sms SET status = 'sent', sent_time = datetime('now') WHERE id = ?");
        update.addBindValue(query.value("id"));
        update.exec();
    }
}

void AdvancedSMSManager::refreshBalance()
{
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    QNetworkRequest request(QUrl(m_apiUrl + "/balance"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    QNetworkReply *reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, [=]() {
        if(reply->error() == QNetworkReply::NoError) {
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            double balance = doc.object()["balance"].toDouble();
            qDebug() << "Current SMS balance:" << balance;
        }
        reply->deleteLater();
        manager->deleteLater();
    });
}

void AdvancedSMSManager::initDatabase()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE", "sms_db_connection");
    m_db.setDatabaseName("sms_database.db");

    if (!m_db.open()) {
        qWarning() << "Failed to open SMS database:" << m_db.lastError();
        return;
    }

    QSqlQuery query(m_db);
    query.exec("CREATE TABLE IF NOT EXISTS scheduled_sms ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "phone TEXT NOT NULL, "
               "message TEXT NOT NULL, "
               "type INTEGER NOT NULL, "
               "status TEXT DEFAULT 'pending', "
               "schedule_time TEXT NOT NULL, "
               "sent_time TEXT, "
               "created_at TEXT DEFAULT datetime('now'))");
}

void AdvancedSMSManager::logSMS(const QString &phone, const QString &message,
                                SMSType type, const QString &status, const QDateTime &scheduleTime)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO scheduled_sms (phone, message, type, status, schedule_time) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(phone);
    query.addBindValue(message);
    query.addBindValue(type);
    query.addBindValue(status);
    query.addBindValue(scheduleTime.toString(Qt::ISODate));
    query.exec();
}

void AdvancedSMSManager::scheduleSMS(const QString &phone, const QString &message,
                                     const QDateTime &scheduleTime, SMSType type)
{
    logSMS(phone, message, type, "pending", scheduleTime);
    qDebug() << "SMS scheduled for" << scheduleTime.toString();
}

QString AdvancedSMSManager::generatePaymentReminder(const QString &name, const QDate &dueDate, double amount)
{
    return QString("Cher %1, rappel: votre paiement de %2 DT est dû pour le %3. "
                   "Merci de régulariser votre situation. BUY WAY")
        .arg(name)
        .arg(amount, 0, 'f', 2)  // Format avec 2 décimales
        .arg(dueDate.toString("dd/MM/yyyy"));
}

QString AdvancedSMSManager::generateContractAlert(const QString &name, const QDate &endDate)
{
    return QString("Cher %1, votre contrat se termine le %2. "
                   "Merci de contacter le service client pour le renouvellement. BUY WAY")
        .arg(name)
        .arg(endDate.toString("dd/MM/yyyy"));
}

void AdvancedSMSManager::sendDirectSMS(const QString &phone, const QString &message, SMSType type)
{
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    QNetworkRequest request(QUrl(m_apiUrl + "/send"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    QJsonObject json;
    json["phone"] = phone;
    json["message"] = message;
    json["sender"] = m_senderName;

    qDebug() << "Sending SMS to:" << phone;
    qDebug() << "API URL:" << m_apiUrl + "/send";

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());
    connect(reply, &QNetworkReply::finished, [=]() {
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "SMS sent successfully to" << phone;
        } else {
            qWarning() << "Failed to send SMS:" << reply->errorString();
            qWarning() << "HTTP Status Code:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        }

        logSMS(phone, message, type, reply->error() == QNetworkReply::NoError ? "sent" : "failed");
        reply->deleteLater();
        manager->deleteLater();
    });
}
