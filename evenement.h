#ifndef EVENEMENT_H
#define EVENEMENT_H

#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include <string>
#include <QDebug>
#include <QSqlQuery>
#include <QVariant>

using namespace std;

class Evenement
{
private:
    int ID_EVENEMENT;
    string NOM;
    string DESCRIPTION;
    string DATE_DEBUT;
    string DATE_FIN;

public:
    Evenement();
    Evenement(int id, string nom, string description, string date_debut, string date_fin);

    // Getters
    int get_ID_EVENEMENT();
    string get_NOM();
    string get_DESCRIPTION();
    string get_DATE_DEBUT();
    string get_DATE_FIN();

    // Setters
    void set_ID_EVENEMENT(int id);
    void set_NOM(string nom);
    void set_DESCRIPTION(string description);
    void set_DATE_DEBUT(string date_debut);
    void set_DATE_FIN(string date_fin);

    // CRUD methods
    bool ajouter_evenement();
    QSqlQuery afficher_evenement();
    bool modifier_evenement();
    bool supprimer_evenement(int id);
    void rechercher_evenement(int id);
    void trier_evenement();
    void filtrer_evenement();
    bool exporter_pdfLiwa();
    bool exporter_excelLiwa();

protected:
           // Any protected members if needed
};

#endif // EVENEMENT_H
