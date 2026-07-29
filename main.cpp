#include <QApplication>
#include <QTimer>
#include <QDebug>
#include "login.h"
#include "mainwindow.h"
#include "connection.h"
#include "qdialog.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    // Connexion à la base de données
    Connection c;
    if (c.createconnect()) {
        w.showNotification("DataBase is Connected");
    } else {
        w.showNotification("DataBase is not Connected");
    }
    loginferes loginDialog;
    if (loginDialog.exec() == QDialog::Accepted) {
        MainWindow w;
        w.show();
        w.showNotification("DataBase is Connected");
        return a.exec();
    }

    return 0; // user closed login or failed

    // Affichage de la fenêtre principale
    w.show();

    return a.exec();
}
