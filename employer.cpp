#include "employer.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>
#include <QMessageBox>


// Constructors
Employer::Employer() {}

Employer::Employer( QString id,  QString nom,  QString prenom,
                   QString poste,  QString num,  QString email,
                   QString password,  QString datee,  QString genre)
    : id(id), nom(nom), prenom(prenom), poste(poste), num(num), email(email),
    password(password), datee(datee), genre(genre)
{
}

// Add a new employer
bool Employer::ajouterEmployer()
{   // Requête SQL après validation
    QSqlQuery query;
    query.prepare("INSERT INTO employer (id, nom, prenom, poste, num, email, password, datee, genre) "
                  "VALUES (:id, :nom, :prenom, :poste, :num, :email, :password, :datee, :genre)");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":poste", poste);
    query.bindValue(":num", num);
    query.bindValue(":email", email);
    query.bindValue(":password", password);
    query.bindValue(":datee", datee);
    query.bindValue(":genre", genre);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur", "Erreur lors de l'ajout de l'employé : " + query.lastError().text());
        return false;
    }

    QMessageBox::information(nullptr, "Succès", "Employé ajouté avec succès !");
    return true;
}

// Fetch all employers
QSqlQuery Employer::afficherEmployer()
{
    QSqlQuery query;
    query.prepare("SELECT id, nom, prenom, poste, num, email, password, datee, genre FROM employer");
    if (!query.exec()) {
        qDebug() << "Error fetching employers:" << query.lastError().text();
    }
    return query;
}

bool Employer::modifierEmployer()
{

    QSqlQuery query;
    query.prepare("UPDATE employer SET nom = :nom, prenom = :prenom, poste = :poste, "
                  "num = :num, email = :email, password = :password, datee = :datee, genre = :genre "
                  "WHERE id = :id");

    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":poste", poste);
    query.bindValue(":num", num);
    query.bindValue(":email", email);
    query.bindValue(":password", password);
    query.bindValue(":datee", datee);
    query.bindValue(":genre", genre);
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error updating employer:" << query.lastError();
        return false;
    }

    return true;
}

// Delete an employer by id
bool Employer::supprimerEmployer(const QString &id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM employer WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error deleting employer:" << query.lastError().text();
        return false;
    }
    return true;
}

// Setters
void Employer::setId(const QString &id) { this->id = id; }
void Employer::setNom(const QString &nom) { this->nom = nom; }
void Employer::setPrenom(const QString &prenom) { this->prenom = prenom; }
void Employer::setPoste(const QString &poste) { this->poste = poste; }
void Employer::setNum(const QString &num) { this->num = num; }
void Employer::setEmail(const QString &email) { this->email = email; }
void Employer::setPassword(const QString &password) { this->password = password; }
void Employer::setdatee(const QString &datee) { this->datee = datee; }
void Employer::setGenre(const QString &genre) { this->genre = genre; }

// Getters
QString Employer::getId() const { return id; }
QString Employer::getNom() const { return nom; }
QString Employer::getPrenom() const { return prenom; }
QString Employer::getPoste() const { return poste; }
QString Employer::getNum() const { return num; }
QString Employer::getEmail() const { return email; }
QString Employer::getPassword() const { return password; }
QString Employer::getdatee() const { return datee; }
QString Employer::getGenre() const { return genre; }
