#ifndef EMPLOYER_H
#define EMPLOYER_H

#include <QString>
#include <QSqlQuery>

class Employer {
private:
    QString id;
    QString nom;
    QString prenom;
    QString poste;
    QString num;
    QString email;
    QString password;
    QString datee;
    QString genre;

public:
    // Constructors
    Employer();
    Employer( QString id,  QString nom,  QString prenom,
              QString poste,  QString num,  QString email,
              QString password,  QString datee,  QString genre);

    // CRUD Functions
    bool ajouterEmployer();
    QSqlQuery afficherEmployer();
    bool modifierEmployer();
    bool supprimerEmployer(const QString &id);

    // Setters
    void setId(const QString &id);
    void setNom(const QString &nom);
    void setPrenom(const QString &prenom);
    void setPoste(const QString &poste);
    void setNum(const QString &num);
    void setEmail(const QString &email);
    void setPassword(const QString &password);
    void setdatee(const QString &datee);
    void setGenre(const QString &genre);

    // Getters
    QString getId() const;
    QString getNom() const;
    QString getPrenom() const;
    QString getPoste() const;
    QString getNum() const;
    QString getEmail() const;
    QString getPassword() const;
    QString getdatee() const;
    QString getGenre() const;
};

#endif // EMPLOYER_H
