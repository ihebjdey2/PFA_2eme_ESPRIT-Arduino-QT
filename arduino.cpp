#include <QDebug>
#include <QtNetwork/QSslSocket>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>
#include <QUrl>
#include <QByteArray>
#include <QTextStream>
#include <QSettings>
#include "arduino.h"
//#include <Wire.h>
//#include <LiquidCrystal_I2C.h>


Arduino::Arduino(QObject *parent)
    : QObject(parent), serial(new QSerialPort(this)), mouvementDetecte(false)
{
    // Configuration de base du port série
    serial->setPortName("COM4");  // Spécifiez le port série
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);
}

Arduino::~Arduino()
{
    if (serial->isOpen()) {
        serial->close();
    }
}

bool Arduino::initSerialPort()
{
    if (!serial->open(QIODevice::ReadWrite)) {
        qDebug() << "Erreur lors de l'ouverture du port série!";
        return false;
    }
    qDebug() << "Port série ouvert avec succès!";
    return true;
}

bool Arduino::isMotionDetected() const
{
    return mouvementDetecte;
}

void Arduino::sendEmail(const QString &subject, const QString &body)
{
    // Charger les informations de configuration à partir du fichier INI
    QSettings settings("config.ini", QSettings::IniFormat);

    QString username = settings.value("SMTP/username").toString();
    QString password = settings.value("SMTP/password").toString();
    QString path = settings.value("SMTP/path").toString();

    qDebug() << "Chemin de répertoire : " << path;

    // Créer une connexion SSL pour SMTP (Gmail)
    QSslSocket *smtpSocket = new QSslSocket(this);
    smtpSocket->connectToHostEncrypted("smtp.gmail.com", 465);  // Gmail SMTP avec SSL

    if (!smtpSocket->waitForConnected(5000)) {
        qDebug() << "Échec de la connexion au serveur SMTP: " << smtpSocket->errorString();
        return;
    }
    qDebug() << "Connecté au serveur SMTP";

    // Envoyer les commandes SMTP
    QTextStream stream(smtpSocket);
    stream << "EHLO localhost\r\n";
    smtpSocket->waitForBytesWritten();
    qDebug() << "EHLO envoyé";

    // Se connecter avec le nom d'utilisateur et le mot de passe
    stream << "AUTH LOGIN\r\n";
    smtpSocket->waitForBytesWritten();
    qDebug() << "Authentification avec AUTH LOGIN";

    stream << username.toUtf8().toBase64() << "\r\n";  // Nom d'utilisateur en base64
    smtpSocket->waitForBytesWritten();
    qDebug() << "Nom d'utilisateur envoyé";

    stream << password.toUtf8().toBase64() << "\r\n";  // Mot de passe en base64
    smtpSocket->waitForBytesWritten();
    qDebug() << "Mot de passe envoyé";

    // Envoyer l'email
    stream << "MAIL FROM:<" << username << ">\r\n";  // Votre adresse e-mail
    smtpSocket->waitForBytesWritten();
    qDebug() << "MAIL FROM envoyé";

    stream << "RCPT TO:<hiba.chebbi@esprit.tn>\r\n";  // Destinataire
    smtpSocket->waitForBytesWritten();
    qDebug() << "RCPT TO envoyé";

    stream << "DATA\r\n";
    smtpSocket->waitForBytesWritten();
    qDebug() << "DATA envoyé";

    // Ajouter l'objet et le corps de l'email
    stream << "Subject: " << subject << "\r\n";
    stream << "To: <hiba.chebbi@esprit.tn>\r\n";  // Destinataire
    stream << "From: <" << username << ">\r\n";  // Votre adresse e-mail
    stream << "Content-Type: text/plain; charset=UTF-8\r\n";
    stream << "\r\n";  // Séparation des headers et du corps
    stream << body << "\r\n";
    stream << ".\r\n";  // Fin de l'e-mail
    smtpSocket->waitForBytesWritten();
    qDebug() << "Corps de l'e-mail envoyé";

    // Quitter la session SMTP
    stream << "QUIT\r\n";
    smtpSocket->waitForBytesWritten();
    qDebug() << "QUIT envoyé";

    smtpSocket->close();
    qDebug() << "E-mail envoyé avec succès!";
}

void Arduino::detectMotion()
{
    // Suppose que les données de l'Arduino indiquent la détection de mouvement
    if (serial->canReadLine()) {
        QByteArray data = serial->readLine();
        if (data == "MOUVEMENT_DETECTE\n") {
            mouvementDetecte = true;
            emit motionDetectedSignal();  // Envoi du signal quand un mouvement est détecté
            qDebug() << "Mouvement détecté!";
            sendEmail("Mouvement détecté", "Un mouvement a été détecté par le capteur Arduino.");
        }
    }
}
/*

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Définition de l'adresse I2C (modifie 0x27 si ton LCD a une autre adresse)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Définition des broches
const int pirPin = 7;
const int ledPin = 5;
const int buzzerPin = 6;
const int buttonPin = 4;

bool etatAlarme = false; // Variable pour suivre l'état de l'alarme

String code="";
void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Bouton actif en LOW

  Serial.begin(9600);
 // Serial.println("Système prêt. En attente de mouvement...");

  lcd.init(); // Initialisation de l'écran
  lcd.backlight(); // Allume le rétroéclairage
  lcd.setCursor(0 , 0);
  lcd.print("Systeme pret");
}

void loop() {
  int motionDetected = digitalRead(pirPin);
  int buttonState = digitalRead(buttonPin); // LOW si appuyé

  // Si un mouvement est détecté, activer l'alarme
  if (motionDetected == HIGH) {
      Serial.println("1");


  }

  // Si bouton est pressé, désactiver l'alarme
  if (buttonState == LOW) {
    //Serial.println("Bouton pressé. Alarme désactivée.");
    etatAlarme = false;

    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Alarme arretee");
    delay(1000); // Un petit délai pour laisser le texte affiché
  }

  // Si l'alarme est activée, clignoter LED et buzzer
  if (etatAlarme) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000); // Joue un son à 1000 Hz
    delay(200);
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    delay(200);
  }



while (Serial.available()) {
    char c = Serial.read();
    if (c == '1') {
          if (!etatAlarme)
           {
            lcd.clear();
         lcd.setCursor(0, 0);
      lcd.print("Mouvement");
      lcd.setCursor(0, 1);
      lcd.print("detecte !");
       }
    etatAlarme = true;
     }
     if (etatAlarme)
     {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000); // Joue un son à 1000 Hz
    delay(200);
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    delay(200);
  }
     else {
      code += c;
    }
  }




  delay(100); // Petite pause
}

*/

/*#include "arduinohandler.h"
#include <QEventLoop>

ArduinoHandler::ArduinoHandler(const QString &portName, QObject *parent)
    : QObject(parent), m_portName(portName), awaitingHandshakeResponse(false)
{
    serial = new QSerialPort(this);
    connectionCheckTimer = new QTimer(this);
    connect(connectionCheckTimer, &QTimer::timeout, this, &ArduinoHandler::sendHandshake);
}

ArduinoHandler::~ArduinoHandler()
{
    if (serial->isOpen())
        serial->close();
    delete connectionCheckTimer;
    delete serial;
}

int ArduinoHandler::connectArduino()
{
    serial->setPortName(m_portName);
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);

    if (!serial->open(QIODevice::ReadWrite)) {
        qDebug() << "Failed to open port" << m_portName << ":" << serial->errorString();
        return 1;
    }

    qDebug() << "Connected to port" << m_portName;

    // Remplace les anciens slots par unifié
    connect(serial, &QSerialPort::readyRead, this, &ArduinoHandler::handleSerialData);

    // Start periodic connection check (every 3 seconds)
    connectionCheckTimer->start(3000);

    // Initial handshake (délai plus long)
    QTimer::singleShot(2000, this, &ArduinoHandler::sendHandshake);

    return 0;
}

bool ArduinoHandler::checkArduinoConnection()
{
    if (!serial->isOpen()) {
        return false;
    }

    sendHandshake();

    QEventLoop loop;
    QTimer::singleShot(500, &loop, &QEventLoop::quit);
    loop.exec();

    return !awaitingHandshakeResponse;
}

void ArduinoHandler::sendHandshake()
{
    if (!serial->isOpen()) {
        emit connectionStatusChanged(false);
        return;
    }

    awaitingHandshakeResponse = true;
    serial->write("QT_PING?\n");
    serial->flush();

    QTimer::singleShot(500, this, [this]() {
        if (awaitingHandshakeResponse) {
            awaitingHandshakeResponse = false;
            emit connectionStatusChanged(false);
            qDebug() << "Arduino connection timeout";
        }
    });
}

void ArduinoHandler::handleSerialData()
{
    while (serial->canReadLine()) {
        QString line = QString::fromUtf8(serial->readLine()).trimmed();
        qDebug() << "Received line:" << line;

        if (line == "ARDUINO_PONG!") {
            awaitingHandshakeResponse = false;
            emit connectionStatusChanged(true);
            qDebug() << "Arduino connection confirmed";
        } else {
            QString id = line;

            QSqlQuery query;
            query.prepare("SELECT DESCRIPTION FROM RECLAMATION WHERE ID_RECLAMATION = :id");
            query.bindValue(":id", id);

            QString response;
            if (query.exec() && query.next()) {
                QString description = query.value(0).toString();

                QSqlQuery update;
                update.prepare("UPDATE RECLAMATION SET RESOLUTION = 'traitee' WHERE ID_RECLAMATION = :id");
                update.bindValue(":id", id);
                update.exec();

                response = "VALID:" + id + ":" + description + "\n";
            } else {
                response = "INVALID:" + id + "\n";
            }

            serial->write(response.toUtf8());
            qDebug() << "Sent response:" << response.trimmed();
        }
    }
}

void ArduinoHandler::writeToArduino(const QByteArray &data)
{
    if (!serial->isOpen()) {
        qDebug() << "Serial port not open. Cannot write data.";
        return;
    }

    qint64 bytesWritten = serial->write(data);
    if (bytesWritten == -1) {
        qDebug() << "Failed to write to serial port:" << serial->errorString();
    } else if (bytesWritten != data.size()) {
        qDebug() << "Incomplete data sent to Arduino";
    } else {
        qDebug() << "Data sent to Arduino:" << data;
    }
}

bool ArduinoHandler::isSerialPortOpen() const
{
    return serial->isOpen();
}
*/
