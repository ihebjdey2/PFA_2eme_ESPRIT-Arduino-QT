#ifndef ARDUINO_H
#define ARDUINO_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QtNetwork/QSslSocket>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>
#include <QUrl>
#include <QByteArray>


class Arduino : public QObject
{
    Q_OBJECT

public:
    explicit Arduino(QObject *parent = nullptr);
    ~Arduino();

    bool initSerialPort();  // Initialisation du port série
    void detectMotion();    // Détection du mouvement
    bool isMotionDetected() const;  // Accesseur pour l'état de la détection de mouvement
    void sendEmail(const QString &subject, const QString &body); // Fonction pour envoyer un email

signals:
    void motionDetectedSignal();  // Signal pour alerter d'un mouvement

private:
    QSerialPort *serial;  // Port série pour la communication avec l'Arduino
    bool mouvementDetecte; // Variable pour l'état du mouvement détecté
    QNetworkAccessManager *networkManager;  // Gestionnaire de requêtes réseau pour l'envoi d'email
};
#endif


/*#ifndef ARDUINO_H
#define ARDUINO_H
#include <QtSerialPort>
class arduino
{
public:
    arduino();
    ~arduino();
    int connect_arduino();
    int close_arduino();
    int write_to_arduino(QByteArray);
    QByteArray read_from_arduino();
   QSerialPort* get_serial(){return serial;}
    QString getarduino_port_name(){return arduino_port_name;}
     int show_message_on_lcd(const QString& message);

private:
    QSerialPort* serial;
   static const quint16 arduino_uno_vendor_id=9025;
    static const quint16 arduino_uno_producy_id=67;
    QString arduino_port_name;
    bool arduino_is_available;
    QByteArray data;

};
#endif // ARDUINO_H
*/
/*#ifndef ARDUINOHANDLER_H
#define ARDUINOHANDLER_H

#include <QObject>
#include <QSerialPort>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>

class ArduinoHandler : public QObject
{
    Q_OBJECT
public:
    explicit ArduinoHandler(const QString &portName, QObject *parent = nullptr);
    ~ArduinoHandler();

    int connectArduino();
    bool checkArduinoConnection();
    void writeToArduino(const QByteArray &data);
    bool isSerialPortOpen() const;
     void readFromArduino();

signals:
    void connectionStatusChanged(bool connected);

private slots:

    void handleSerialData();
    void sendHandshake();

private:
    QSerialPort *serial;
    QString m_portName;
    QTimer *connectionCheckTimer;
    bool awaitingHandshakeResponse;
};

#endif // ARDUINOHANDLER_H
*/
