#include "locataires.h"
#include <QSqlError>
#include <QPdfWriter>
#include <QPainter>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QDir>

using namespace std;

Locataires::Locataires() {
    // Constructeur par défaut
}

Locataires::Locataires(string id, string nom, string date_debut, string date_fin, string contact, string activite, string statut)
    : id(id), nom(nom), date_debut_contrat(date_debut), date_fin_contrat(date_fin),
    contact(contact), activite(activite), statut(statut) {
    // Constructeur initialisé
}

bool Locataires::ajouter_locataire() {
    QSqlQuery query;
    query.prepare("INSERT INTO LOCATAIRES (ID_LOCATAIRES, NOM, DEBUT_CONTRAT, FIN_CONTRAT, CONTACT, ACTIVITE, STATUT) "
                  "VALUES (:id, :nom, :date_debut, :date_fin, :contact, :activite, :statut)");

    query.bindValue(":id", QString::fromStdString(this->id));
    query.bindValue(":nom", QString::fromStdString(this->nom));
    query.bindValue(":date_debut", QString::fromStdString(this->date_debut_contrat));
    query.bindValue(":date_fin", QString::fromStdString(this->date_fin_contrat));
    query.bindValue(":contact", QString::fromStdString(this->contact));
    query.bindValue(":activite", QString::fromStdString(this->activite));
    query.bindValue(":statut", QString::fromStdString(this->statut));

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'ajout du locataire :" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery Locataires::afficher_locataires() {
    QSqlQuery query;
    query.prepare("SELECT * FROM LOCATAIRES");
    query.exec();
    return query;
}

bool Locataires::update_locataires() {
    QSqlQuery query;
    query.prepare("UPDATE LOCATAIRES SET DEBUT_CONTRAT = :date_debut, FIN_CONTRAT = :date_fin, CONTACT = :contact, ACTIVITE = :activite, STATUT = :statut, NOM = :nom WHERE ID_LOCATAIRES = :id");

    query.bindValue(":id", QString::fromStdString(id));
    query.bindValue(":date_debut", QString::fromStdString(date_debut_contrat));
    query.bindValue(":date_fin", QString::fromStdString(date_fin_contrat));
    query.bindValue(":contact", QString::fromStdString(contact));
    query.bindValue(":activite", QString::fromStdString(activite));
    query.bindValue(":statut", QString::fromStdString(statut));
    query.bindValue(":nom", QString::fromStdString(nom));

    if (!query.exec()) {
        qDebug() << "Erreur lors de la mise à jour du locataire :" << query.lastError().text();
        return false;
    }
    return true;
}

bool Locataires::delete_locataire(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM LOCATAIRES WHERE ID_LOCATAIRES = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Erreur lors de la suppression du locataire :" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery Locataires::rechercher_locataire(int id) {
    QSqlQuery query;
    query.prepare("SELECT * FROM LOCATAIRES WHERE ID_LOCATAIRES = :id");
    query.bindValue(":id", id);
    query.exec();
    return query;
}

void Locataires::export_pdf() {
    QString fileName = "locataires_export.pdf";
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize::A4);
    pdfWriter.setResolution(300);

    QPainter painter(&pdfWriter);
    painter.setPen(Qt::black);

    const int margin = 100;
    const int rowHeight = 200;
    int yPos = margin;

    QFont font("Arial", 12, QFont::Bold);
    painter.setFont(font);

    // Titre du document
    painter.drawText(margin, yPos, "Liste des Locataires");
    yPos += rowHeight;

    font.setPointSize(10);
    font.setBold(false);
    painter.setFont(font);

    // En-tête du tableau
    painter.drawText(margin, yPos, "ID");
    painter.drawText(margin + 200, yPos, "Nom");
    painter.drawText(margin + 700, yPos, "Début Contrat");
    painter.drawText(margin + 1200, yPos, "Fin Contrat");
    painter.drawText(margin + 1700, yPos, "Contact");
    painter.drawText(margin + 2200, yPos, "Activité");
    painter.drawText(margin + 2700, yPos, "Statut");

    yPos += rowHeight;

    QSqlQuery query = afficher_locataires();

    while (query.next()) {
        painter.drawText(margin, yPos, query.value("ID_LOCATAIRES").toString());
        painter.drawText(margin + 200, yPos, query.value("NOM").toString());
        painter.drawText(margin + 700, yPos, query.value("DEBUT_CONTRAT").toString());
        painter.drawText(margin + 1200, yPos, query.value("FIN_CONTRAT").toString());
        painter.drawText(margin + 1700, yPos, query.value("CONTACT").toString());
        painter.drawText(margin + 2200, yPos, query.value("ACTIVITE").toString());
        painter.drawText(margin + 2700, yPos, query.value("STATUT").toString());

        yPos += rowHeight;
    }

    painter.end();
    qDebug() << "PDF exporté avec succès :" << fileName;
}

void Locataires::export_excel() {
    QString fileName = "locataires_export.csv";
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Échec de l'ouverture du fichier";
        return;
    }

    QTextStream out(&file);
    out << "ID,NOM,Date Début,Date Fin,Contact,Activité,Statut\n";

    QSqlQuery query = afficher_locataires();

    while (query.next()) {
        out << query.value("ID_LOCATAIRES").toString() << ","
            << query.value("NOM").toString() << ","
            << query.value("DEBUT_CONTRAT").toString() << ","
            << query.value("FIN_CONTRAT").toString() << ","
            << query.value("CONTACT").toString() << ","
            << query.value("ACTIVITE").toString() << ","
            << query.value("STATUT").toString() << "\n";
    }

    file.close();
    qDebug() << "CSV exporté avec succès :" << QDir::currentPath() + "/" + fileName;
}
