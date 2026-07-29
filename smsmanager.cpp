#include "smsmanager.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>

SMSManager::SMSManager(QObject *parent) : QObject(parent), m_networkManager(new QNetworkAccessManager(this))
{
}

void SMSManager::configure(const QString& accountSid, const QString& authToken, const QString& twilioPhoneNumber) {
    // Vérification des paramètres
    if(accountSid.isEmpty() || authToken.isEmpty() || twilioPhoneNumber.isEmpty()) {
        qWarning() << "Paramètres Twilio invalides";
        return;
    }

    m_accountSid = accountSid;
    m_authToken = authToken;
    m_twilioPhoneNumber = twilioPhoneNumber;

    // Construction de l'URL avec le protocole HTTPS
    m_apiUrl = QString("https://api.twilio.com/2010-04-01/Accounts/%1/Messages.json").arg(accountSid);
    qDebug() << "URL Twilio configurée :" << m_apiUrl;
}

void SMSManager::sendSMS(const QString &to, const QString &message) {
    QUrl url(QString("https://api.twilio.com/2010-04-01/Accounts/%1/Messages.json").arg(m_accountSid));
    QNetworkRequest request(url);

    // Authentification Basic (UTF-8)
    QString credentials = m_accountSid + ":" + m_authToken;
    QByteArray data = credentials.toUtf8().toBase64();
    request.setRawHeader("Authorization", "Basic " + data);

    // Paramètres POST
    QUrlQuery params;
    params.addQueryItem("To", to);
    params.addQueryItem("From", m_twilioPhoneNumber); // doit être un numéro Twilio validé
    params.addQueryItem("Body", message);

    QByteArray postData = params.query(QUrl::FullyEncoded).toUtf8();
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    // Debug
    qDebug() << "SID utilisé:" << m_accountSid;
    qDebug() << "AUTH_TOKEN utilisé:" << m_authToken;
    qDebug() << "FROM utilisé:" << m_twilioPhoneNumber;
    qDebug() << "Authorization header:" << "Basic " + data;
    qDebug() << "POST data:" << postData;

    QNetworkReply *reply = m_networkManager->post(request, postData);
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            emit smsSent(true, "SMS envoyé avec succès !");
        } else {
            emit smsSent(false, "Erreur Twilio : " + reply->errorString());
        }
        reply->deleteLater();
    });
}
QString SMSManager::generatePaymentReminder(const QString& name, const QDate& dueDate, double amount)
{
    return QString("Cher %1, rappel: votre paiement de %2 DT est dû pour le %3. "
                   "Merci de régulariser votre situation.")
        .arg(name)
        .arg(amount, 0, 'f', 2)
        .arg(dueDate.toString("dd/MM/yyyy"));
}

QString SMSManager::generateContractAlert(const QString& name, const QDate& endDate)
{
    return QString("Cher %1, votre contrat se termine le %2. "
                   "Merci de contacter notre service pour le renouvellement.")
        .arg(name)
        .arg(endDate.toString("dd/MM/yyyy"));
}
