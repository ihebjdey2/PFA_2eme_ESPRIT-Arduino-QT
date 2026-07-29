#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <QMainWindow>
#include <QObject>
#include <QQuickItem>
#include <QWidget>
#include <string>
#include <QDebug>
#include <QSqlQuery>
#include <QVariant>

using namespace std;

class Transaction
{
private:
    int id_transaction;
    string date_transaction;
    float montant_transaction;
    string type_transaction;
    string description_transaction;
    string categorie_transaction;
    string mode_paiement_transaction;

public:
    Transaction();
    Transaction(int id, string date, float montant, string type, string description, string categorie, string mode_paiement);
    //getter
    int get_id_transaction();
    string get_date_transaction();
    float get_montant_transaction();
    string get_type_transaction();
    string get_description_transaction();
    string get_categorie_transaction();
    string get_mode_paiement_transaction();
    //setter
    void set_id_transaction(int id_transaction);
    void set_date_transaction(string date_transaction);
    void set_montant_transaction(float montant_transaction);
    void set_type_transaction(string type_transaction);
    void set_description_transaction(string description_transaction);
    void set_categorie_transaction(string categorie_transaction);
    void set_mode_paiement_transaction(string mode_paiement_transaction);
    //methode
    bool ajouter_transaction();
    QSqlQuery afficher_transaction();
    bool update_transaction();
    bool delete_transaction(int id);
    QSqlQuery rechercher_transaction(int id);
    QSqlQuery afficher_transaction_trie(const QString &champ);
    void trier_transaction();
    void filtrer_transaction();
    bool export_pdf();
    bool export_excel();

protected:


};

#endif // TRANSACTION_H
