    #include "transaction.h"
#include <QSqlError>
#include <QPdfWriter>
#include <QPainter>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QDir>
Transaction::Transaction() {
    // Constructor implementation
}

Transaction::Transaction(int id, string date, float montant, string type, string description, string categorie, string mode_paiement)
    : id_transaction(id), date_transaction(date), montant_transaction(montant), type_transaction(type),
    description_transaction(description), categorie_transaction(categorie), mode_paiement_transaction(mode_paiement) {
    // Constructor implementation
}

bool Transaction::ajouter_transaction() {
    QSqlQuery query;
    query.prepare("INSERT INTO TRANSACTION (DATE_TRANSACTION, MONTANT_TRANSACTION, DESCRIPTION_TRANSACTION, TYPE_TRANSACTION, MODE_PAIEMENT_TRANSACTION, CATEGORIE_TRANSACTION) "
                  "VALUES (TO_DATE(:date, 'YYYY-MM-DD'), :montant, :description, :type, :mode, :categorie)");

    query.bindValue(":date", QString::fromStdString(date_transaction));  // Format YYYY-MM-DD attendu
    query.bindValue(":montant", montant_transaction);
    query.bindValue(":description", QString::fromStdString(description_transaction));
    query.bindValue(":type", QString::fromStdString(type_transaction));
    query.bindValue(":mode", QString::fromStdString(mode_paiement_transaction));
    query.bindValue(":categorie", QString::fromStdString(categorie_transaction));

    if (!query.exec()) {
        qDebug() << "Error adding transaction:" << query.lastError();
        return false;
    }
    return true;
}

QSqlQuery Transaction::afficher_transaction() {
    QSqlQuery query;
    query.prepare("SELECT IDTRANSACTION, "
                  "TO_CHAR(DATE_TRANSACTION, 'YYYY-MM-DD') AS DATE_TRANSACTION, "
                  "MONTANT_TRANSACTION, "
                  "DESCRIPTION_TRANSACTION, "
                  "TYPE_TRANSACTION, "
                  "MODE_PAIEMENT_TRANSACTION, "
                  "CATEGORIE_TRANSACTION "
                  "FROM TRANSACTION");
    query.exec();
    return query;
}
QSqlQuery Transaction::afficher_transaction_trie(const QString &champ) {
    QSqlQuery query;

    // Construire une requête SQL dynamique pour trier selon le champ donné
    QString queryString = QString(
                              "SELECT IDTRANSACTION, "
                              "TO_CHAR(DATE_TRANSACTION, 'YYYY-MM-DD') AS DATE_TRANSACTION, "
                              "MONTANT_TRANSACTION, "
                              "DESCRIPTION_TRANSACTION, "
                              "TYPE_TRANSACTION, "
                              "MODE_PAIEMENT_TRANSACTION, "
                              "CATEGORIE_TRANSACTION "
                              "FROM TRANSACTION "
                              "ORDER BY %1").arg(champ);

    query.prepare(queryString);

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'exécution de la requête triée:" << query.lastError().text();
    }

    return query;
}
bool Transaction::update_transaction() {
    QSqlQuery query;
    query.prepare("UPDATE TRANSACTION "
                  "SET DATE_TRANSACTION = TO_DATE(:date, 'YYYY-MM-DD'), "
                  "MONTANT_TRANSACTION = :montant, "
                  "DESCRIPTION_TRANSACTION = :description, "
                  "TYPE_TRANSACTION = :type, "
                  "MODE_PAIEMENT_TRANSACTION = :mode, "
                  "CATEGORIE_TRANSACTION = :categorie "
                  "WHERE IDTRANSACTION = :id");
    // Convertir la date au bon format
    QDateTime dateTime = QDateTime::fromString(QString::fromStdString(this->date_transaction), "yyyy-MM-dd");
    QString formattedDate = dateTime.toString("yyyy-MM-dd");

    // Bind values to the query
    query.bindValue(":date", formattedDate);
    query.bindValue(":montant", this->montant_transaction);
    query.bindValue(":description", QString::fromStdString(this->description_transaction));
    query.bindValue(":type", QString::fromStdString(this->type_transaction));
    query.bindValue(":mode", QString::fromStdString(this->mode_paiement_transaction));
    query.bindValue(":categorie", QString::fromStdString(this->categorie_transaction));
    query.bindValue(":id", this->id_transaction);

    if (!query.exec()) {
        qDebug() << "Error updating transaction:" << query.lastError().text();
        return false;
    }
    return true;
}


bool Transaction::delete_transaction(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM TRANSACTION WHERE IDTRANSACTION = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error deleting transaction:" << query.lastError();
        return false;
    }
    return true;
}

QSqlQuery Transaction::rechercher_transaction(int id) {
    QSqlQuery query;
    query.prepare("SELECT * FROM TRANSACTION WHERE IDTRANSACTION = :id");
    query.bindValue(":id", id);
    query.exec();
    return query;
}

bool Transaction::export_pdf() {
    try {
        // Define the output PDF file name
        QString fileName = QDir::currentPath() + "/Exports/transactions_export.pdf";

        // Ensure the directory exists
        QDir dir;
        if (!dir.exists("Exports")) {
            if (!dir.mkpath("Exports")) {
                qDebug() << "Failed to create directory: Exports";
                return false;
            }
        }

        // Check if the file can be opened for writing
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly)) {
            qDebug() << "Failed to open file for writing:" << file.errorString();
            return false;
        }
        file.close();

        // Create a PDF writer object
        QPdfWriter pdfWriter(fileName);
        pdfWriter.setPageSize(QPageSize::A4);
        pdfWriter.setResolution(300); // Higher resolution for better quality

        // Create a painter to draw on the PDF
        QPainter painter;
        if (!painter.begin(&pdfWriter)) {
            qDebug() << "Failed to initialize QPainter.";
            return false;
        }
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
        QSqlQuery query = afficher_transaction();

        // Loop through the query results and draw each transaction
        while (query.next()) {
            painter.drawText(margin, yPos, query.value("IDTRANSACTION").toString());
            painter.drawText(margin + 500, yPos, query.value("DATE_TRANSACTION").toString());
            painter.drawText(margin + 1500, yPos, query.value("MONTANT_TRANSACTION").toString());
            painter.drawText(margin + 2500, yPos, query.value("TYPE_TRANSACTION").toString());
            painter.drawText(margin + 3500, yPos, query.value("DESCRIPTION_TRANSACTION").toString());
            painter.drawText(margin + 4500, yPos, query.value("CATEGORIE_TRANSACTION").toString());
            painter.drawText(margin + 5500, yPos, query.value("MODE_PAIEMENT_TRANSACTION").toString());

            yPos += rowHeight;

            // Check if we need a new page
            if (yPos > pdfWriter.height() - margin) {
                pdfWriter.newPage();
                yPos = margin;
                // Redraw headers on new page
                painter.drawText(margin, yPos, "ID");
                painter.drawText(margin + 500, yPos, "Date");
                painter.drawText(margin + 1500, yPos, "Montant");
                painter.drawText(margin + 2500, yPos, "Type");
                painter.drawText(margin + 3500, yPos, "Description");
                painter.drawText(margin + 4500, yPos, "Catégorie");
                painter.drawText(margin + 5500, yPos, "Mode Paiement");
                yPos += rowHeight;
                painter.drawLine(margin, yPos, 5700, yPos);
                yPos += rowHeight / 2;
            }
        }

        // End the painting process
        painter.end();
        qDebug() << "PDF exported successfully to" << fileName;
        return true; // Success
    } catch (const std::exception &e) {
        qDebug() << "Error exporting PDF:" << e.what();
        return false; // Failure
    }
}
bool Transaction::export_excel() {
    try {
        // Define the output CSV file name
        QString fileName = QDir::currentPath() + "/Exports/transactions_export.csv";

        // Ensure the directory exists
        QDir dir;
        if (!dir.exists("Exports")) {
            if (!dir.mkpath("Exports")) {
                qDebug() << "Failed to create directory: Exports";
                return false;
            }
        }

        // Open the file for writing
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Failed to open file for writing:" << file.errorString();
            return false;
        }

        // Use QTextStream to write to the file
        QTextStream out(&file);

        // Write headers
        out << "\"ID\",\"Date\",\"Montant\",\"Type\",\"Description\",\"Catégorie\",\"Mode Paiement\"\n";

        // Fetch all transactions
        QSqlQuery query = afficher_transaction();
        if (!query.exec()) {
            qDebug() << "Failed to execute query:" << query.lastError().text();
            file.close();
            return false;
        }

        // Write data
        while (query.next()) {
            out << "\"" << query.value("IDTRANSACTION").toString() << "\","
                << "\"" << query.value("DATE_TRANSACTION").toString() << "\","
                << "\"" << query.value("MONTANT_TRANSACTION").toString() << "\","
                << "\"" << query.value("TYPE_TRANSACTION").toString() << "\","
                << "\"" << query.value("DESCRIPTION_TRANSACTION").toString() << "\","
                << "\"" << query.value("CATEGORIE_TRANSACTION").toString() << "\","
                << "\"" << query.value("MODE_PAIEMENT_TRANSACTION").toString() << "\"\n";
        }

        // Close the file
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
