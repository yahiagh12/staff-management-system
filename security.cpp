#include "security.h"
#include <QSqlError>
#include <QDebug>
Security::Security() : id(0), nomAgence(""), contact(""), niveauPermission(0) {}

Security::Security(int id, QString nomAgence, QString contact, int niveauPermission)
    : id(id), nomAgence(nomAgence), contact(contact), niveauPermission(niveauPermission) {}

int Security::getid() const {
    return id;
}

QString Security::getNomAgence() const {
    return nomAgence;
}

QString Security::getContact() const {
    return contact;
}

int Security::getNiveauPermission() const {
    return niveauPermission;
}

void Security::setId(int id) {
    this->id = id;
}

void Security::setNomAgence(QString nomAgence) {
    this->nomAgence = nomAgence;
}

void Security::setContact(QString contact) {
    this->contact = contact;
}

void Security::setNiveauPermission(int niveauPermission) {
    this->niveauPermission = niveauPermission;
}

bool Security::ajouter() {
    QSqlQuery query;
    query.prepare("INSERT INTO SECURITY (ID, NOM_AGENCE, CONTACT, NIVEAU_PERMISSION) "
                  "VALUES (:id, :nomAgence, :contact, :niveauPermission)");
    query.bindValue(":id", id);
    query.bindValue(":nomAgence", nomAgence);
    query.bindValue(":contact", contact);
    query.bindValue(":niveauPermission", niveauPermission);

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'exécution de la requête:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Security::supprimer(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM SECURITY WHERE ID = :id");
    query.bindValue(":id", id);
    return query.exec();
}
bool Security::modifier(int id, QString nomAgence, QString contact, int niveauPermission) {
    QSqlQuery query;

    query.prepare("SELECT COUNT(*) FROM SECURITY WHERE ID = :id");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next() || query.value(0).toInt() == 0) {
        qDebug() << "ID non trouvé pour la modification.";
        return false;
    }

    query.prepare("UPDATE SECURITY SET NOM_AGENCE = :nomAgence, CONTACT = :contact, "
                  "NIVEAU_PERMISSION = :niveauPermission WHERE ID = :id");

    query.bindValue(":nomAgence", nomAgence);
    query.bindValue(":contact", contact);
    query.bindValue(":niveauPermission", niveauPermission);
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Erreur lors de la modification:" << query.lastError().text();
        return false;
    }

    return true;
}
QSqlQueryModel *Security::afficher() {
    QSqlQueryModel *model = new QSqlQueryModel();

    model->setQuery("SELECT * FROM SECURITY");

    if (model->lastError().isValid()) {
        qDebug() << "Erreur lors de l'affichage:" << model->lastError().text();
    }

    return model;
}
