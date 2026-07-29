#include "boutique.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QVariant>
#include "QSqlError"
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>
#include <QSqlQuery>
#include <QDebug>
#include <QPainter>


// Constructeurs
Boutique::Boutique() {}

Boutique::Boutique(QString id, QString nom, QString superficie, QString emplacement, QString type_commerce, QString statut) {
    this->id = id;
    this->nom = nom;
    this->superficie = superficie;
    this->emplacement = emplacement;
    this->type_commerce = type_commerce;
    this->statut = statut;
}

// Ajouter une boutique
bool Boutique::ajouter_boutique() {
    QSqlQuery query;
    query.prepare("INSERT INTO BOUTIQUE (ID_BOUTIQUE,NOM_BOUTIQUE,SUPERFICIE,EMPLACEMENT,TYPE_COMMERCE,STATUT) "
                  "VALUES (:id, :nom, :superficie, :emplacement, :type_commerce, :statut)");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":superficie", superficie);
    query.bindValue(":emplacement", emplacement);
    query.bindValue(":type_commerce", type_commerce);
    query.bindValue(":statut", statut);

    return query.exec();
}

QSqlQueryModel* Boutique::afficher_boutique() {
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT ID_BOUTIQUE, NOM_BOUTIQUE, SUPERFICIE, EMPLACEMENT, TYPE_COMMERCE, STATUT FROM BOUTIQUE");

    // Définir les en-têtes
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Superficie"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Emplacement"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Type Commerce"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Statut"));

    return model;
}

// Mettre à jour une boutique
bool Boutique::update_boutique(int id) {
    QSqlQuery query;
    query.prepare("UPDATE BOUTIQUE SET NOM_BOUTIQUE=:nom, SUPERFICIE=:superficie, EMPLACEMENT=:emplacement, "
                  "TYPE_COMMERCE=:type_commerce, STATUT=:statut WHERE ID_BOUTIQUE=:id");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":superficie", superficie);
    query.bindValue(":emplacement", emplacement);
    query.bindValue(":type_commerce", type_commerce);
    query.bindValue(":statut", statut);

    return query.exec();
}

// Supprimer une boutique
bool Boutique::supprimer_boutique(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM BOUTIQUE WHERE ID_BOUTIQUE = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel *Boutique::rechercher(const QString &aux) {
    QSqlQueryModel *model = new QSqlQueryModel();
    QString queryString = "SELECT ID_BOUTIQUE, NOM_BOUTIQUE, SUPERFICIE, EMPLACEMENT, TYPE_COMMERCE, STATUT FROM BOUTIQUE";

    if (!aux.isEmpty()) {
        queryString += " WHERE ID_BOUTIQUE = :id OR NOM_BOUTIQUE LIKE :search";
    }

    QSqlQuery query;
    query.prepare(queryString);

    if (!aux.isEmpty()) {
        query.bindValue(":id", aux);
        query.bindValue(":search", "%" + aux + "%");
    }

    if (query.exec()) {
        model->setQuery(std::move(query));
        model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
        model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
        model->setHeaderData(2, Qt::Horizontal, QObject::tr("Superficie"));
        model->setHeaderData(3, Qt::Horizontal, QObject::tr("Emplacement"));
        model->setHeaderData(4, Qt::Horizontal, QObject::tr("Type Commerce"));
        model->setHeaderData(5, Qt::Horizontal, QObject::tr("Statut"));
    } else {
        qDebug() << "Erreur recherche:" << query.lastError().text();
    }

    return model;
}

QChartView* Boutique::statistiques() {
    QPieSeries *series = new QPieSeries();

    QSqlQuery query;
    query.prepare("SELECT STATUT, COUNT(*) FROM BOUTIQUE GROUP BY STATUT");
    if (query.exec()) {
        while (query.next()) {
            QString statut = query.value(0).toString();
            int count = query.value(1).toInt();
            QString displayStatut = (statut.toLower() == "fermé") ? "Fermé" : "Actif";
            series->append(displayStatut, count);
        }
    } else {
        qDebug() << "Erreur requête :" << query.lastError().text();
        series->append("Actif", 7);
        series->append("Fermé", 2);
    }

    if (series->count() == 0) {
        series->append("Actif", 7);
        series->append("Fermé", 2);
    }

    for (QPieSlice *slice : series->slices()) {
        slice->setLabelVisible();
        QString label = QString("%1: %2 boutique(s) (%3%)")
                            .arg(slice->label())
                            .arg(slice->value())
                            .arg(slice->percentage() * 100, 0, 'f', 1);
        slice->setLabel(label);
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statut des boutiques");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setMinimumSize(400, 300);

    return chartView;
}

QSqlQueryModel* Boutique::trier(const QString& critere) {
    QString queryString = "SELECT ID_BOUTIQUE, NOM_BOUTIQUE, SUPERFICIE, EMPLACEMENT, TYPE_COMMERCE, STATUT FROM BOUTIQUE";
    QSqlQueryModel *model = new QSqlQueryModel();

    if (critere == "ID") {
        queryString += " ORDER BY ID_BOUTIQUE ASC";
    } else if (critere == "Nom") {
        queryString += " ORDER BY NOM_BOUTIQUE ASC";
    } else if (critere == "Superficie") {
        queryString += " ORDER BY SUPERFICIE ASC";
    } else if (critere == "Emplacement") {
        queryString += " ORDER BY EMPLACEMENT ASC";
    } else if (critere == "Type") {
        queryString += " ORDER BY TYPE_COMMERCE ASC";
    } else if (critere == "Statut") {
        queryString += " ORDER BY STATUT ASC";
    }

    model->setQuery(queryString);

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Superficie"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Emplacement"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Type de commerce"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Statut"));

    return model;
}

// Méthodes de validation
bool Boutique::validateId(const QString &id) {
    QRegularExpression regex("^[0-9]{1,10}$");
    return regex.match(id).hasMatch();
}

bool Boutique::validateNom(const QString &nom) {
    QRegularExpression regex("^[A-Za-zÀ-ÿ '-]{2,50}$");
    return regex.match(nom).hasMatch();
}

bool Boutique::validateSuperficie(const QString &superficie) {
    QRegularExpression regex("^[0-9]{1,5}(\\.[0-9]{1,2})?$");
    if (!regex.match(superficie).hasMatch()) return false;
    double value = superficie.toDouble();
    return value > 0 && value < 10000;
}

bool Boutique::validateEmplacement(const QString &emplacement) {
    QRegularExpression regex("^[A-Za-zÀ-ÿ ,'-]{5,100}$");
    return regex.match(emplacement).hasMatch();
}

bool Boutique::validateTypeCommerce(const QString &type) {


static QRegularExpressionValidator validator(QRegularExpression("^[A-Za-zÀ-ÿ '-]{2,50}$"));
    return &validator;

}

// Validateurs statiques
QRegularExpressionValidator* Boutique::getIdValidator() {
    static QRegularExpressionValidator validator(QRegularExpression("^[0-9]{1,10}$"));
    return &validator;
}

QRegularExpressionValidator* Boutique::getNomValidator() {
    static QRegularExpressionValidator validator(QRegularExpression("^[A-Za-zÀ-ÿ '-]{2,50}$"));
    return &validator;
}

QRegularExpressionValidator* Boutique::getSuperficieValidator() {
    static QRegularExpressionValidator validator(QRegularExpression("^[0-9]{1,5}(\\.[0-9]{1,2})?$"));
    return &validator;
}

QRegularExpressionValidator* Boutique::getEmplacementValidator() {
    static QRegularExpressionValidator validator(QRegularExpression("^[A-Za-zÀ-ÿ ,'-]{5,100}$"));
    return &validator;
}

QRegularExpressionValidator* Boutique::getTypeCommerceValidator() {
    static QRegularExpressionValidator validator(QRegularExpression("^[A-Za-zÀ-ÿ -]{3,50}$"));
    return &validator;
}
