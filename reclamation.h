#ifndef RECLAMATION_H
#define RECLAMATION_H

#include <QMainWindow>
#include <QObject>
#include <QQuickItem>
#include <QWidget>
#include <string>
#include <QDebug>
#include <QSqlQuery>
#include <QVariant>


using namespace std;

class reclamation
{
private:
    int id_reclamation;
    string date_reclamation;
    float priorite_reclamation;
    string resolution_reclamation;
    string description_reclamation;
    string etat_reclamation;
    string id_locataire;
public:
    reclamation();
    reclamation(int id, string date, float priorite_reclamation, string resolution_reclamation, string description_reclamation, string etat_reclamation , string id_locataire);
    //getter
    int get_id_reclamation();
    string get_date_reclamation();
    float get_priorite_reclamation();
    string get_resolution_reclamation();
    string get_description_reclamation();
    string get_etat_reclamation();
    string get_id_locataire(string id_locataire);


    //setter
    void set_id_reclamation(int id_reclamation);
    void set_date_reclamation(string date_reclamation);
    void set_priorite_reclamation(float priorite_reclamation);
    void set_resolution_reclamation(string resolution_reclamation);
    void set_description_reclamation(string description_reclamation);
    void set_etat_reclamation(string etat_reclamation);
    void set_id_locataire(string id_locataire);
    //methode
    bool adem_ajouter_reclamation();
    QSqlQuery adem_afficher_reclamation();
    bool adem_update_reclamation();
    bool adem_delete_reclamation(int id);
    void adem_rechercher_reclamation(int id);
    void adem_trier_reclamation();
    void adem_filtrer_reclamation();
    void adem_export_pdf();
    void adem_export_excel();
    static bool adem_isValidID(const QString &id);



protected:


};

#endif // RECLAMATION_H
