#include "evenement.h"
#include <QSqlError>
#include <QPdfWriter>
#include <QPainter>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QDir>
Evenement::Evenement() {
    // Default constructor
}

Evenement::Evenement(int id, string nom, string description, string date_debut, string date_fin)
    : ID_EVENEMENT(id), NOM(nom), DESCRIPTION(description), DATE_DEBUT(date_debut), DATE_FIN(date_fin) {
}

int Evenement::get_ID_EVENEMENT() { return ID_EVENEMENT; }
string Evenement::get_NOM() { return NOM; }
string Evenement::get_DESCRIPTION() { return DESCRIPTION; }
string Evenement::get_DATE_DEBUT() { return DATE_DEBUT; }
string Evenement::get_DATE_FIN() { return DATE_FIN; }

void Evenement::set_ID_EVENEMENT(int id) { ID_EVENEMENT = id; }
void Evenement::set_NOM(string nom) { NOM = nom; }
void Evenement::set_DESCRIPTION(string description) { DESCRIPTION = description; }
void Evenement::set_DATE_DEBUT(string date_debut) { DATE_DEBUT = date_debut; }
void Evenement::set_DATE_FIN(string date_fin) { DATE_FIN = date_fin; }


// CRUD methods implementation
bool Evenement::ajouter_evenement() {
    QSqlQuery query;
    query.prepare("INSERT INTO EVENEMENT (ID_EVENEMENT, NOM, DESCRIPTION, DATE_DEBUT, DATE_FIN) "
                  "VALUES (evenement_seq.NEXTVAL, :nom, :description, TO_DATE(:date_debut, 'YYYY-MM-DD'), TO_DATE(:date_fin, 'YYYY-MM-DD'))");

    query.bindValue(":nom", QString::fromStdString(NOM));
    query.bindValue(":description", QString::fromStdString(DESCRIPTION));
    query.bindValue(":date_debut", QString::fromStdString(DATE_DEBUT));
    query.bindValue(":date_fin", QString::fromStdString(DATE_FIN));

    if (!query.exec()) {
        qDebug() << "Error adding event:" << query.lastError().text();
        return false;
    }
    return true;
}


QSqlQuery Evenement::afficher_evenement() {
    QSqlQuery query;
    query.prepare("SELECT ID_EVENEMENT, NOM, DESCRIPTION, "
                  "TO_CHAR(DATE_DEBUT, 'YYYY-MM-DD') AS DATE_DEBUT, "
                  "TO_CHAR(DATE_FIN, 'YYYY-MM-DD') AS DATE_FIN "
                  "FROM EVENEMENT");
    query.exec();
    return query;
}

bool Evenement::modifier_evenement() {
    QSqlQuery query;
    query.prepare("UPDATE EVENEMENT "
                  "SET NOM = :nom, DESCRIPTION = :description, "
                  "DATE_DEBUT = TO_DATE(:date_debut, 'YYYY-MM-DD'), "
                  "DATE_FIN = TO_DATE(:date_fin, 'YYYY-MM-DD') "
                  "WHERE ID_EVENEMENT = :id");

    query.bindValue(":nom", QString::fromStdString(NOM));
    query.bindValue(":description", QString::fromStdString(DESCRIPTION));
    query.bindValue(":date_debut", QString::fromStdString(DATE_DEBUT));
    query.bindValue(":date_fin", QString::fromStdString(DATE_FIN));
    query.bindValue(":id", ID_EVENEMENT);

    if (!query.exec()) {
        qDebug() << "Error updating event:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Evenement::supprimer_evenement(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM EVENEMENT WHERE ID_EVENEMENT = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error deleting event:" << query.lastError().text();
        return false;
    }
    return true;
}

void Evenement::rechercher_evenement(int id) {
    QSqlQuery query;
    query.prepare("SELECT * FROM EVENEMENT WHERE ID_EVENEMENT = :id");
    query.bindValue(":id", id);
    query.exec();
}

bool Evenement::exporter_pdfLiwa() {
    try {
        QString dirPath = QDir::currentPath() + "/Exports";
        QString fileName = dirPath + "/evenements_export.pdf";
        QDir dir;

        if (!dir.exists()) {
            if (!dir.mkpath(".")) {
                qDebug() << "Failed to create directory: Exports";
                return false;
            }
        }

        QPdfWriter pdfWriter(fileName);
        pdfWriter.setPageSize(QPageSize::A4);
        pdfWriter.setResolution(300);

        QPainter painter;
        if (!painter.begin(&pdfWriter)) {
            qDebug() << "Failed to initialize QPainter.";
            return false;
        }

        const int margin = 80;
        const int lineHeight = 50;
        int yPos = margin;

        // Header Styling
        QFont titleFont("Arial", 12, QFont::Bold);
        painter.setFont(titleFont);
        painter.drawText(QRect(margin, yPos, pdfWriter.width() - 2 * margin, lineHeight),
                         Qt::AlignCenter, "Event Report"
                         ""
                         "");
        yPos += lineHeight * 2;

        // Table Header
        QFont headerFont("Arial", 12, QFont::Bold);
        painter.setFont(headerFont);
        painter.drawText(margin, yPos, "ID");
        painter.drawText(margin + 500, yPos, "Name");
        painter.drawText(margin + 1000, yPos, "Description");
        painter.drawText(margin + 1500, yPos, "Start Date");
        painter.drawText(margin + 2000, yPos, "End Date");

        yPos += lineHeight;

        yPos += 10;

        // Data Styling
        QFont bodyFont("Arial", 10);
        painter.setFont(bodyFont);

        QSqlQuery query = afficher_evenement();

        while (query.next()) {
            QString id = query.value("ID_EVENEMENT").toString();
            QString name = query.value("NOM").toString();
            QString description = query.value("DESCRIPTION").toString();
            QString startDate = query.value("DATE_DEBUT").toDate().toString("dd/MM/yyyy");
            QString endDate = query.value("DATE_FIN").toDate().toString("dd/MM/yyyy");

            painter.drawText(margin, yPos, id);
            painter.drawText(margin + 500, yPos, name);
            painter.drawText(margin + 1000, yPos, description);
            painter.drawText(margin + 1500, yPos, startDate);
            painter.drawText(margin + 2000, yPos, endDate);

            yPos += lineHeight;

            // New page check
            if (yPos > pdfWriter.height() - margin) {
                pdfWriter.newPage();
                yPos = margin;

                painter.setFont(headerFont);
                painter.drawText(margin, yPos, "ID");
                painter.drawText(margin + 500, yPos, "Name");
                painter.drawText(margin + 1000, yPos, "Description");
                painter.drawText(margin + 1500, yPos, "Start Date");
                painter.drawText(margin + 2000, yPos, "End Date");

                yPos += lineHeight;
                yPos += 10;

                painter.setFont(bodyFont);
            }
        }

        painter.end();
        qDebug() << "PDF exported successfully to" << fileName;
        return true;

    } catch (const std::exception &e) {
        qDebug() << "Error exporting PDF:" << e.what();
        return false;
    }
}


bool Evenement::exporter_excelLiwa() {

    try {
        QString fileName = QDir::currentPath() + "/Exports/evenements_export.csv";
        QDir dir;

        if (!dir.exists("Exports")) {
            if (!dir.mkpath("Exports")) {
                qDebug() << "Failed to create directory: Exports";
                return false;
            }
        }

        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Failed to open file for writing:" << file.errorString();
            return false;
        }

        QTextStream out(&file);
        out << "\"ID\",\"Name\",\"Description\",\"Start Date\",\"End Date\"\n";

        QSqlQuery query = afficher_evenement();
        if (!query.exec()) {
            qDebug() << "Failed to execute query:" << query.lastError().text();
            file.close();
            return false;
        }

        while (query.next()) {
            out << "\"" << query.value("ID_EVENEMENT").toString() << "\","
                << "\"" << query.value("NOM").toString() << "\","
                << "\"" << query.value("DESCRIPTION").toString() << "\","
                << "\"" << query.value("DATE_DEBUT").toString() << "\","
                << "\"" << query.value("DATE_FIN").toString() << "\"\n";
        }

        file.close();
        qDebug() << "CSV exported successfully to" << fileName;
        return true;
    } catch (const std::exception &e) {
        qDebug() << "Error exporting CSV:" << e.what();
        return false;
    } catch (...) {
        qDebug() << "Unknown error occurred while exporting CSV.";
        return false;
    }
}
