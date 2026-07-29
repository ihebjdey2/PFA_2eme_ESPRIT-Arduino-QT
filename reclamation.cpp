#include "reclamation.h"
#include <QSqlError>
#include <QPdfWriter>
#include <QPainter>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QDir>
reclamation::reclamation()

{
}

reclamation::reclamation(int id, string date, float priorite, string resolution, string description, string etat, string id_locataire)
    : id_reclamation(id),
    date_reclamation(date),
    priorite_reclamation(priorite),
    resolution_reclamation(resolution),
    description_reclamation(description),
    etat_reclamation(etat),
    id_locataire(id_locataire)
{
}



bool reclamation::adem_ajouter_reclamation() {
    // Vérifie d'abord si l'ID existe déjà
    /*  if (adem_isValidID(QString::number(id_reclamation))) {
        qDebug() << "ID_RECLAMATION déjà existant:" << id_reclamation;
        return false;
    }*/

    QSqlQuery query;
    /*   query.prepare("INSERT INTO RECLAMATION (ID_RECLAMATION, DESCRIPTION, RESOLUTION, ORDRE_PRIORITE, DATE_DE_RECLAMATION, ETAT_RECLAMATION, ID_LOCATAIRE) "
                  "VALUES (seq_reclamation_id.NEXTVAL, :description, :resolution, :ordre, TO_DATE(:date, 'YYYY-MM-DD'), :etat, :id_locataire)");
*/query.prepare("INSERT INTO RECLAMATION (DESCRIPTION, RESOLUTION, ORDRE_PRIORITE, DATE_DE_RECLAMATION, ETAT_RECLAMATION, ID_LOCATAIRES) "
                  "VALUES (:description, :resolution, :ordre, TO_DATE(:date, 'YYYY-MM-DD'), :etat, :id_locataires)");

    query.bindValue(":description", QString::fromStdString(description_reclamation));
    query.bindValue(":resolution", QString::fromStdString(resolution_reclamation));
    query.bindValue(":ordre", QString::number(priorite_reclamation)); // <-- CORRIGÉ ICI
    query.bindValue(":date", QString::fromStdString(date_reclamation));
    query.bindValue(":etat", QString::fromStdString(etat_reclamation));
    query.bindValue(":id_locataires", QString::fromStdString(id_locataire).toInt()); // <-- bien "id_locataires" avec "s"

    if (!query.exec()) {
        qDebug() << "Error adding transaction:" << query.lastError().text();
        return false;
    }

    return true;

}


QSqlQuery reclamation::adem_afficher_reclamation() {
    QSqlQuery query;
    query.prepare("SELECT * FROM RECLAMATION");
    query.exec();
    return query;
}

bool reclamation::adem_update_reclamation() {
    QSqlQuery query;
    query.prepare("UPDATE RECLAMATION SET DESCRIPTION=:description, RESOLUTION=:resolution , ORDRE_PRIORITE=:ordre, DATE_DE_RECLAMATION=:date, ETAT_RECLAMATION=:etat, ID_LOCATAIRE=:id_locataire WHERE ID_RECLAMATION=:id");

    // Utiliser la date au format correct
    query.bindValue(":id", this->id_reclamation);
    query.bindValue(":date", QString::fromStdString(date_reclamation));  // Format YYYY-MM-DD attendu
    query.bindValue(":description", QString::fromStdString(description_reclamation));
    query.bindValue(":resolution",QString::fromStdString(resolution_reclamation));
    query.bindValue(":ordre",priorite_reclamation);
    query.bindValue(":etat", QString::fromStdString(etat_reclamation));


    if (!query.exec()) {
        qDebug() << "Error updating transaction:" << query.lastError().text();
        return false;
    }
    return true;
}

bool reclamation::adem_delete_reclamation(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM RECLAMATION WHERE ID_RECLAMATION=:id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error deleting reclamation :" << query.lastError();
        return false;
    }
    return true;
}

void reclamation::adem_rechercher_reclamation(int id) {
    QSqlQuery query;
    query.prepare("SELECT * FROM RECLAMATION WHERE ID_RECLAMATION = :id");
    query.bindValue(":id", id);
    query.exec();
}

void reclamation::adem_export_pdf() {
    // Define the output PDF file name
    QString fileName = "reclamation_export.pdf";

    // Create a PDF writer object
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize::A4);
    pdfWriter.setResolution(300); // Higher resolution for better quality

    // Create a painter to draw on the PDF
    QPainter painter(&pdfWriter);
    painter.setPen(Qt::black);

    // Define some formatting constants
    const int margin = 100; // Margin from edges
    const int rowHeight = 200; // Height for each row
    const int fontSize = 10;
    int yPos = margin; // Starting Y position

    // Set font
    QFont font("Arial", fontSize);
    painter.setFont(font);

    // Title
    painter.drawText(margin, yPos, "Transaction Report");
    yPos += rowHeight * 2; // Extra space after title

    // Headers
    painter.drawText(margin, yPos, "ID");
    painter.drawText(margin + 500, yPos, "Date");
    painter.drawText(margin + 1500, yPos, "Montant");
    painter.drawText(margin + 2500, yPos, "Type");
    painter.drawText(margin + 3500, yPos, "Description");
    painter.drawText(margin + 4500, yPos, "Catégorie");
    painter.drawText(margin + 5500, yPos, "Mode Paiement");
    yPos += rowHeight;

    // Draw a line under headers
    painter.drawLine(margin, yPos, 5700, yPos);
    yPos += rowHeight / 2;

    // Fetch all transactions
    QSqlQuery query = adem_afficher_reclamation();


    /*
    query.prepare("INSERT INTO RECLAMATION (ID_RECLAMATION,DESCRIPTION,RESOLUTION,ORDRE_PRIORITE,DATE_DE_RECLAMATION,ID_LOCATAIRE)"  */


    // Loop through the query results and draw each transaction
    while (query.next()) {
        painter.drawText(margin, yPos, query.value("ID_RECLAMATION").toString());
        painter.drawText(margin + 500, yPos, query.value("DESCRIPTION").toString());
        painter.drawText(margin + 1500, yPos, query.value("RESOLUTION").toString());
        painter.drawText(margin + 2500, yPos, query.value("ORDRE_PRIORITE").toString());
        painter.drawText(margin + 3500, yPos, query.value("DATE_DE_RECLAMATION").toString());
        painter.drawText(margin + 4500, yPos, query.value("ETAT_RECLAMATION").toString());
        painter.drawText(margin + 5500, yPos, query.value("ID_LOCATAIRES").toString());

        yPos += rowHeight;

        // Check if we need a new page
        if (yPos > pdfWriter.height() - margin) {
            pdfWriter.newPage();
            yPos = margin;
            // Redraw headers on new page
            painter.drawText(margin, yPos, "ID");
            painter.drawText(margin + 500, yPos, "Date");
            painter.drawText(margin + 1500, yPos, "description");
            painter.drawText(margin + 2500, yPos, "resolution");
            painter.drawText(margin + 3500, yPos, "ordre_priorite");
            painter.drawText(margin + 4500, yPos, "date reclamation");
            painter.drawText(margin + 5500, yPos, "catégorie");
            yPos += rowHeight;
            painter.drawLine(margin, yPos, 5700, yPos);
            yPos += rowHeight / 2;
        }
    }

    // End the painting process
    painter.end();
    qDebug() << "PDF exported successfully to" << fileName;
}

void reclamation::adem_export_excel() {
    // Define the output CSV file name
    QString fileName = "transactions_export.csv";

    // Open the file for writing
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for writing";
        return;
    }

    QTextStream out(&file);

    // Write headers
    out << "ID,Date,Montant,Type,Description,Catégorie,Mode Paiement\n";

    // Fetch all transactions
    QSqlQuery query = adem_afficher_reclamation();

    // Write data
    while (query.next()) {
        out << query.value("ID_RECLAMATION").toString() << ","
            << query.value("DESCRIPTION").toString() << ","
            << query.value("RESOLUTION").toString() << ","
            << query.value("ORDRE_PRIORITE").toString() << ","
            << query.value("DATE_DE_RECLAMATION").toString() << ","
            << query.value("ETAT_RECLAMATION").toString() << ","
            << query.value("ID_LOCATAIRES").toString() << "\n";
    }

    file.close();
    qDebug() << "CSV exported successfully to" << QDir::currentPath() + "/" + fileName;
}
bool reclamation::adem_isValidID(const QString &id)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM RECLAMATION WHERE ID_RECLAMATION = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    } else {
        qDebug() << "DB error:" << query.lastError().text();
        return false;
    }
}

