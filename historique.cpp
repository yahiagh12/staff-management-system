#include "historique.h"
#include <QDebug>
#include <QSqlError>
Historique::Historique() {}

Historique::Historique(QString operation, QString details)
    : operation(operation), details(details) {}

QString Historique::getOperation() const {
    return operation;
}

QString Historique::getDetails() const {
    return details;
}

void Historique::setOperation(const QString &operation) {
    this->operation = operation;
}

void Historique::setDetails(const QString &details) {
    this->details = details;
}

bool Historique::ajouterHistorique() {
    QSqlQuery query;
    query.prepare("INSERT INTO historique (operation, details, timestamp) "
                  "VALUES (:operation, :details, SYSDATE)");
    query.bindValue(":operation", operation);
    query.bindValue(":details", details);

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'ajout au historique:" << query.lastError().text();
        return false;
    }
    return true;
}
QSqlQueryModel *Historique::afficherHistorique() {
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT id, operation, details, timestamp FROM historique ORDER BY timestamp DESC");
    return model;
}
