#ifndef ADVANCEDSMSMANAGER_H
#define ADVANCEDSMSMANAGER_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QSqlDatabase>
#include "apihandler.h"

class AdvancedSMSManager : public QObject
{
    Q_OBJECT
public:
    enum SMSType {
        PaymentReminder,
        ContractAlert,
        CustomMessage
    };
    Q_ENUM(SMSType)

    explicit AdvancedSMSManager(QObject *parent = nullptr);

    // Configuration
    bool configure(const QString &apiKey, const QString &senderName, const QString &apiUrl);

    // Gestion des SMS
    void checkScheduledSMS();
    void refreshBalance();
    void initDatabase();
    void logSMS(const QString &phone, const QString &message, SMSType type,
                const QString &status = "", const QDateTime &scheduleTime = QDateTime());
    void scheduleSMS(const QString &phone, const QString &message,
                     const QDateTime &scheduleTime, SMSType type);

    // Génération de messages
    QString generatePaymentReminder(const QString &name, const QDate &dueDate, double amount);
    QString generateContractAlert(const QString &name, const QDate &endDate);

    // Envoi de SMS
    bool sendSMS(const QString &phone, const QString &message);
    void sendDirectSMS(const QString &phone, const QString &message, SMSType type);

private:
    QString m_apiKey;
    QString m_senderName;
    QString m_apiUrl;
    QSqlDatabase m_db;
    ApiHandler *m_apiHandler;
};

#endif // ADVANCEDSMSMANAGER_H
