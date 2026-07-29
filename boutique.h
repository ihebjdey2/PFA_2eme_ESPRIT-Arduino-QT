#ifndef BOUTIQUE_H
#define BOUTIQUE_H

#include <QString>
#include <QSqlQueryModel>
#include <QRegularExpressionValidator>
#include <QtCharts/QChartView>


class Boutique {
public:
    // Constructeurs
    Boutique();
    Boutique(QString id, QString nom, QString superficie, QString emplacement, QString type_commerce, QString statut);

    // Méthodes CRUD
    bool ajouter_boutique();
    static QSqlQueryModel* afficher_boutique();
    bool update_boutique(int id);
    bool supprimer_boutique(int id);

    // Méthodes de recherche et tri
    static QSqlQueryModel* rechercher(const QString &aux);
    static QSqlQueryModel* trier(const QString& critere);

    // Méthodes statistiques
    static QChartView* statistiques();

    // Méthodes de validation
    static bool validateId(const QString &id);
    static bool validateNom(const QString &nom);
    static bool validateSuperficie(const QString &superficie);
    static bool validateEmplacement(const QString &emplacement);
    static bool validateTypeCommerce(const QString &type);

    // Validateurs statiques
    static QRegularExpressionValidator* getIdValidator();
    static QRegularExpressionValidator* getNomValidator();
    static QRegularExpressionValidator* getSuperficieValidator();
    static QRegularExpressionValidator* getEmplacementValidator();
    static QRegularExpressionValidator* getTypeCommerceValidator();

private:
    QString id;
    QString nom;
    QString superficie;
    QString emplacement;
    QString type_commerce;
    QString statut;
};

#endif // BOUTIQUE_H
