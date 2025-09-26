#include "sponso.h"
#include<QDebug>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QVariant>

#include"connexion.h"

sponso::sponso()
       : m_id(0) ,m_nom("") ,m_type("") ,m_type_contribution("") ,m_publicite("") ,m_adresse_mail("") , m_montant (0.0)
{
}
sponso::sponso(int id, const QString &nom, const QString &type, double montant,
               const QString &publicite, const QString &adresse_mail, const QString &type_contribution)
    : m_id(id), m_nom(nom), m_type(type), m_montant(montant),
      m_publicite(publicite), m_adresse_mail(adresse_mail), m_type_contribution(type_contribution)
{
    // No additional operations are needed in the constructor body for now
}
    QString sponso::getNom() const{return m_nom;}
    QString sponso::getType() const{return m_type;}
    double sponso::getMontant() const{return m_montant;}
    QString sponso::getType_Contribution() const{return m_type_contribution;}
    QString sponso::getPublicite() const{return m_publicite;}
    QString sponso::getAdresse_mail() const{return m_adresse_mail;}

bool sponso::ajouter()
{
    if (m_nom.isEmpty()) {
            qDebug() << "Error: Name (NOM) cannot be empty.";
            return false;
        }
        if (m_type.isEmpty()) {
            qDebug() << "Error: Type (TYPE) cannot be empty.";
            return false;
        }
        if (m_montant <= 0.0) {
            qDebug() << "Error: MONTANT must be a positive integer.";
            return false;
        }
        if (m_type_contribution.isEmpty()) {
            qDebug() << "Error: type_contribution (TYPE_CONTRIBUTION) cannot be empty.";
            return false;
        }
        if (m_adresse_mail.isEmpty()) {
            qDebug() << "Error: Adresse_mail (ADRESSE_MAIL) cannot be empty.";
            return false;
        }
        if (m_publicite.isEmpty()) {
            qDebug() << "Error: Publicite (PUBLICITE) cannot be empty.";
            return false;
        }
    QSqlQuery query;
    query.prepare("INSERT INTO sponso (ID ,NOM, TYPE, TYPE_CONTRIBUTION, PUBLICITE , ADRESSE_MAIL, MONTANT)"
                        "VALUES (:id,:nom,:type,:montant, :type_contribution, :publicite, :adresse_mail)");
    query.bindValue(":id",m_id);
    query.bindValue(":nom",m_nom);
    query.bindValue(":type",m_type);
    query.bindValue(":montant",m_montant);
    query.bindValue(":type_contribution",m_type_contribution);
    query.bindValue(":publicite",m_publicite);
    query.bindValue(":adresse_mail",m_adresse_mail);

    if (!query.exec()) {
            qDebug() << "Error adding sponso:" << query.lastError().text();
            return false;
        }
        return true;
}
QSqlQueryModel* sponso::afficher()
{
    QSqlQueryModel *model= new QSqlQueryModel();
    QSqlQuery query;

    // Prepare the SQL query to fetch all participants
        query.prepare("SELECT * FROM sponso");

        if (!query.exec()) {
            qDebug() << "Query Error:" << query.lastError().text();
            return nullptr;
        }

        if (query.size() == 0) {
            qDebug() << "No sponsor found.";
            return nullptr;
        }

     // Set the query to the model
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom "));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("TYPE"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("TYPE_CONTRIBUTION "));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("PUBLICITE "));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("ADRESSE_MAIL"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr(" MONTANT"));
        return model;

}
bool sponso::supprimer(int id)
{
    QSqlQuery query;
    QString res= QString::number(id);
    query.prepare("Delete from sponso where ID = :id ");
    query.bindValue(":id", res);
    return    query.exec();
}
bool sponso::modifier(int id)
{
    QSqlQuery query;

    // Prepare the SQL update statement
    query.prepare("UPDATE sponso SET NOM = :nom, TYPE = :type, MONTANT = :montant, "
                  "TYPE_CONTRIBUTION = :type_contribution, PUBLICITE = :publicite, ADRESSE_MAIL = :adresse_mail WHERE ID = :id");
    query.bindValue(":id",id);
    query.bindValue(":nom",m_nom);
    query.bindValue(":type",m_type);
    query.bindValue(":montant",m_montant);
    query.bindValue(":type_contribution",m_type_contribution);
    query.bindValue(":publicite",m_publicite);
    query.bindValue(":adresse_mail",m_adresse_mail);

    // Execute the query and return the result
    if (!query.exec()) {
        qDebug() << "Error updating sponso:" << query.lastError().text();
        return false;
    }

    return true;
}



QSqlQueryModel* sponso::rechercher(int id, const QString &nom)
{
    QSqlQueryModel* model = new QSqlQueryModel();

    // Construct the SQL query
    QString queryStr = "SELECT * FROM sponso WHERE 1 = 1"; // Always true condition for dynamic filtering

    // Append conditions based on provided parameters
    if (id != -1) {
        queryStr += " AND ID = :id";
    }
    if (!nom.isEmpty()) {
        queryStr += " AND NOM LIKE :nom";
    }

    // Prepare the query
    QSqlQuery query;
    query.prepare(queryStr);

    // Bind the parameters to prevent SQL injection
    if (id != -1) {
        query.bindValue(":id", id);
    }
    if (!nom.isEmpty()) {
        query.bindValue(":nom", "%" + nom + "%"); // Use LIKE for partial matching
    }

    // Execute the query
    if (!query.exec()) {
        qDebug() << "Erreur SQL: " << query.lastError().text();
        return nullptr;
    }

    // Set the model's query
    model->setQuery(query);

    // Return the model with the results
    return model;
}

