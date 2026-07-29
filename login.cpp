#include "login.h"
#include "ui_login.h"
#include <QInputDialog>
#include <QSqlQuery>
#include <QSqlError>
#include <QSslSocket>
#include <QDebug>
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QMessageBox>
#include <QScreen>
#include <QSettings>

loginferes::loginferes(QWidget* parent) :
    QDialog(parent),
    uiferes(new Ui::loginferes)
{
    uiferes->setupUi(this);

    // Appliquer le style CSS professionnel
    this->setStyleSheet(R"(
        /* Fenêtre principale */
        QDialog {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                                      stop:0 #f8fafc, stop:1 #e2e8f0);
            font-family: 'Segoe UI', -apple-system, BlinkMacSystemFont, sans-serif;
        }

        /* Conteneur principal */
        #mainContainer {
            background-color: white;
            border-radius: 12px;
            border: 1px solid #e2e8f0;
            padding: 40px;
            box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1),
                        0 4px 6px -2px rgba(0, 0, 0, 0.05);
        }

        /* Titre */
        #titleLabel {
            font-size: 24px;
            font-weight: 600;
            color: #1e293b;
            margin-bottom: 24px;
            qproperty-alignment: AlignCenter;
        }

        /* Labels des champs */
        QLabel {
            font-size: 14px;
            font-weight: 500;
            color: #334155;
            margin-bottom: 8px;
        }

        /* Champs de saisie */
        QLineEdit {
            border: 1px solid #cbd5e1;
            border-radius: 8px;
            padding: 12px 16px;
            font-size: 14px;
            min-height: 44px;
            background-color: #ffffff;
            color: #0f172a;
            margin-bottom: 16px;
        }

        QLineEdit:focus {
            border: 1px solid #6366f1;
            outline: none;
            box-shadow: 0 0 0 3px rgba(99, 102, 241, 0.2);
        }

        /* Bouton de connexion */
        #pushButtonferes {
            background-color: #6366f1;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 14px 28px;
            font-size: 15px;
            font-weight: 500;
            min-width: 100%;
            min-height: 44px;
            margin-top: 8px;
            transition: background-color 0.2s;
        }

        #pushButtonferes:hover {
            background-color: #4f46e5;
        }

        #pushButtonferes:pressed {
            background-color: #4338ca;
        }

        /* Bouton mot de passe oublié */
        #btn_forgot_passwordferes {
            background-color: transparent;
            color: #64748b;
            text-decoration: none;
            border: none;
            padding: 0;
            font-size: 13px;
            font-weight: 500;
            margin-top: 16px;
            qproperty-alignment: AlignCenter;
        }

        #btn_forgot_passwordferes:hover {
            color: #475569;
            text-decoration: underline;
        }

        /* Boîtes de message */
        QMessageBox {
            background-color: white;
            border-radius: 8px;
        }

        QMessageBox QLabel {
            color: #1e293b;
            font-size: 14px;
        }

        QMessageBox QPushButton {
            background-color: #6366f1;
            color: white;
            border-radius: 6px;
            padding: 8px 16px;
            min-width: 80px;
        }

        QMessageBox QPushButton:hover {
            background-color: #4f46e5;
        }
    )");

    // Centrer la fenêtre
    QRect screenGeometry = QGuiApplication::primaryScreen()->availableGeometry();
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);
}

loginferes::~loginferes()
{
    delete uiferes;
}

void loginferes::on_pushButtonferes_clicked()
{
    QString username = uiferes->emaillogferes->text();
    QString password = uiferes->passlogferes->text();

    QSqlQuery queryferes;
    queryferes.prepare("SELECT * FROM employer WHERE email = :email AND password = :password");
    queryferes.bindValue(":email", username);
    queryferes.bindValue(":password", password);

    if (queryferes.exec()) {
        if (queryferes.next()) {
            accept();  // Connexion réussie
        } else {
            QMessageBox::warning(this, "Connexion", "Email ou mot de passe incorrect.");
        }
    } else {
        QMessageBox::critical(this, "Erreur Base de Données", queryferes.lastError().text());
    }
}

void loginferes::on_btn_forgot_passwordferes_clicked()
{
    QString email = QInputDialog::getText(this, "Mot de passe oublié", "Veuillez entrer votre email :");
    if (email.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "L'email ne peut pas être vide.");
        return;
    }

    if (!emailExistsInDatabaseferes(email)) {
        QMessageBox::warning(this, "Erreur", "Email non trouvé dans notre système.");
        return;
    }

    QString tempPassword = generateTemporaryPasswordferes();

    if (updatePasswordInDatabaseferes(email, tempPassword)) {
        sendResetEmailferes(email, tempPassword);
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la réinitialisation du mot de passe. Veuillez réessayer.");
    }
}

QString loginferes::generateTemporaryPasswordferes()
{
    const QString chars("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    const int length = 10;
    QString password;
    for (int i = 0; i < length; ++i) {
        int index = QRandomGenerator::global()->bounded(chars.length());
        password.append(chars.at(index));
    }
    return password;
}

bool loginferes::emailExistsInDatabaseferes(const QString &email)
{
    QSqlQuery queryferes;
    queryferes.prepare("SELECT email FROM employer WHERE email = :email");
    queryferes.bindValue(":email", email);
    return queryferes.exec() && queryferes.next();
}

bool loginferes::updatePasswordInDatabaseferes(const QString &email, const QString &newPassword)
{
    QSqlQuery queryferes;
    queryferes.prepare("UPDATE employer SET password = :password WHERE email = :email");
    queryferes.bindValue(":password", newPassword);
    queryferes.bindValue(":email", email);
    return queryferes.exec();
}

void loginferes::sendResetEmailferes(const QString &email, const QString &newPassword)
{
    QString subject = "Réinitialisation de votre mot de passe";
    QString body = QString("Bonjour,\n\nVotre nouveau mot de passe temporaire est : %1\n\n"
                           "Nous vous recommandons de changer ce mot de passe après votre connexion.\n\n"
                           "Cordialement,\nL'équipe de support").arg(newPassword);

    bool sent = sendAutomaticMailferes(email, subject, body);
    if (sent) {
        QMessageBox::information(this, "Email envoyé", "Un email avec un mot de passe temporaire a été envoyé.");
    } else {
        QMessageBox::warning(this, "Erreur", "L'envoi de l'email a échoué. Veuillez réessayer.");
    }
}

bool loginferes::sendAutomaticMailferes(const QString &recipient, const QString &subject, const QString &body)
{
    QSslSocket socketferes;
    socketferes.connectToHostEncrypted("smtp.gmail.com", 465);
    if (!socketferes.waitForEncrypted(5000)) {
        qDebug() << "Échec de connexion :" << socketferes.errorString();
        return false;
    }

    auto sendLineferes = [&](const QString &line) {
        socketferes.write((line + "\r\n").toUtf8());
        socketferes.flush();
        return socketferes.waitForReadyRead(3000);
    };

    auto readResponseferes = [&]() {
        while (socketferes.canReadLine()) {
            QString line = socketferes.readLine();
            if (line.startsWith("4") || line.startsWith("5")) {
                qDebug() << "Erreur SMTP :" << line.trimmed();
                return false;
            }
        }
        return true;
    };

    QSettings settings("config.ini", QSettings::IniFormat);
    QString username = settings.value("SMTP/username").toString();
    QString password = settings.value("SMTP/password").toString();
    QString from = username;

    // Échange SMTP
    if (!readResponseferes()) return false;
    if (!sendLineferes("EHLO smtp.gmail.com")) return false;
    if (!readResponseferes()) return false;
    if (!sendLineferes("AUTH LOGIN")) return false;
    if (!readResponseferes()) return false;
    if (!sendLineferes(QString(username.toUtf8().toBase64()))) return false;
    if (!readResponseferes()) return false;
    if (!sendLineferes(QString(password.toUtf8().toBase64()))) return false;
    if (!readResponseferes()) return false;

    if (!sendLineferes("MAIL FROM:<" + from + ">")) return false;
    if (!readResponseferes()) return false;
    if (!sendLineferes("RCPT TO:<" + recipient + ">")) return false;
    if (!readResponseferes()) return false;

    if (!sendLineferes("DATA")) return false;
    if (!readResponseferes()) return false;

    QString message =
        "From: " + from + "\r\n"
                          "To: " + recipient + "\r\n"
                      "Subject: " + subject + "\r\n"
                    "Content-Type: text/plain; charset=utf-8\r\n"
                    "\r\n" + body + "\r\n.";

    if (!sendLineferes(message)) return false;
    if (!readResponseferes()) return false;
    if (!sendLineferes("QUIT")) return false;

    socketferes.disconnectFromHost();
    return true;
}
