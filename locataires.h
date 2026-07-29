#ifndef LOCATAIRES_H
#define LOCATAIRES_H

#include <QString>
#include <QSqlQuery>
#include <QSqlError>

class Locataires {
public:
    Locataires();
    Locataires(std::string id, std::string nom, std::string date_debut, std::string date_fin, std::string contact, std::string activite, std::string statut);

    bool ajouter_locataire();
    QSqlQuery afficher_locataires();
    bool update_locataires();
    bool delete_locataire(int id);
    QSqlQuery rechercher_locataire(int id);
    void export_pdf();
    void export_excel();

private:
    std::string id;
    std::string nom;
    std::string date_debut_contrat;
    std::string date_fin_contrat;
    std::string contact;
    std::string activite;
    std::string statut;
};

#endif // LOCATAIRES_H
