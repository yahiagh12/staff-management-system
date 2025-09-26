#include "participant.h"
#include <QDebug>
#include <QSqlError>
#include "connexion.h"
#include<QSqlQuery>

Participant::Participant()
    : m_id(0), m_nom(""), m_prenom(""), m_cin(0), m_categorie(""), m_mail(""), m_numt("") // Initialisation par défaut
{
}

Participant::Participant(int id, const QString &nom, const QString &prenom, int cin, const QString &categorie, const QString &mail, const QString &numt)
    : m_id(id), m_nom(nom), m_prenom(prenom), m_cin(cin), m_categorie(categorie), m_mail(mail), m_numt(numt)
{
}

QString Participant::getNom() const { return m_nom; }
QString Participant::getPrenom() const { return m_prenom; }
int Participant::getId() const { return m_id; }
int Participant::getCin() const { return m_cin; }
QString Participant::getCategorie() const { return m_categorie; }
QString Participant::getMail() const { return m_mail; }
QString Participant::getNumt() const { return m_numt; }

bool Participant::ajouter()
{
    // Validate inputs
    if (m_nom.isEmpty()) {
        qDebug() << "Error: Name (NOM) cannot be empty.";
        return false;
    }
    if (m_prenom.isEmpty()) {
        qDebug() << "Error: Prenom (PRENOM) cannot be empty.";
        return false;
    }
    if (m_cin <= 0) {
        qDebug() << "Error: CIN must be a positive integer.";
        return false;
    }
    if (m_categorie.isEmpty()) {
        qDebug() << "Error: Categorie (CATEGORIE) cannot be empty.";
        return false;
    }
    if (m_mail.isEmpty()) {
        qDebug() << "Error: Mail (MAIL) cannot be empty.";
        return false;
    }
    if (m_numt.isEmpty()) {
        qDebug() << "Error: Numt (NUMT) cannot be empty.";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO participant (ID,NOM, PRENOM, CIN, CATEGORIE, MAIL, NUMT) "
                  "VALUES (:id, :nom, :prenom, :cin, :categorie, :mail, :numt)");
    query.bindValue(":id", m_id);
    query.bindValue(":nom", m_nom);
    query.bindValue(":prenom", m_prenom);
    query.bindValue(":cin", m_cin);
    query.bindValue(":categorie", m_categorie);
    query.bindValue(":mail", m_mail);
    query.bindValue(":numt", m_numt);

    if (!query.exec()) {
        qDebug() << "Error adding participant:" << query.lastError().text();
        return false;
    }
    return true;
}


QSqlQueryModel* Participant::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;

    // Prepare the SQL query to fetch all participants
    query.prepare("SELECT * FROM participant");

    if (!query.exec()) {
        qDebug() << "Query Error:" << query.lastError().text();
        return nullptr;
    }

    if (query.size() == 0) {
        qDebug() << "No participants found.";
        return nullptr;
    }

    // Set the query to the model
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOM"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("PRENOM"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("CIN"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("CATEGORIE"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("MAIL"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr("NUMT"));

    return model;
}




bool Participant::supprimer(int id)
{
    QSqlQuery query;
    QString res = QString::number(id);
    query.prepare("DELETE FROM participant WHERE ID = :id");
    query.bindValue(":id", res);
    return query.exec();
}
bool Participant::modifier(int id)
{
    QSqlQuery query;

    // Prepare the SQL update statement
    query.prepare("UPDATE participant SET NOM = :nom, PRENOM = :prenom, CIN = :cin, "
                  "CATEGORIE = :categorie, MAIL = :mail, NUMT = :numt WHERE ID = :id");
    query.bindValue(":id", id);
    query.bindValue(":nom", m_nom);
    query.bindValue(":prenom", m_prenom);
    query.bindValue(":cin", m_cin);
    query.bindValue(":categorie", m_categorie);
    query.bindValue(":mail", m_mail);
    query.bindValue(":numt", m_numt);

    // Execute the query and return the result
    if (!query.exec()) {
        qDebug() << "Error updating participant:" << query.lastError().text();
        return false;
    }

    return true;
}

QSqlQueryModel* Participant::rechercher(int id, const QString &nom)
{
    QSqlQueryModel* model = new QSqlQueryModel();

    // Construct the SQL query
    QString queryStr = "SELECT * FROM participant WHERE 1 = 1"; // Always true condition for dynamic filtering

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
