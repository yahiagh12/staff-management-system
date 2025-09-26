#include "staff.h"
#include <QDebug>
#include "connexion.h"
#include <QRegularExpression>

staff::staff ()
{
    nom="";
    prenom="";
    type="";
    competance="";
    id=0;
}


staff::staff(QString nom ,QString prenom,QString type ,QString competance,int id)
{
    this->id=id;
    this->nom=nom;
    this->prenom=prenom;
    this->type=type;
    this->competance=competance;


}

QString staff::get_nom(){return  nom;}
QString staff::get_prenom(){return prenom;}
int staff::get_id(){return  id;}
QString staff::get_type(){return  type;}
QString staff::get_competance(){return competance;}



QSqlQueryModel * staff::afficher()
{QSqlQueryModel * model= new QSqlQueryModel();
    model->setQuery("select * from staff");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom "));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("type"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("competance"));
    return model;
}
bool staff::ajouter()
{
    QRegularExpression letterOnlyRegex("^[A-Za-z]+$");

    if (!letterOnlyRegex.match(nom).hasMatch()) {
        qDebug() << "Invalid 'nom'. It must contain only letters.";
        return false;
    }

    if (!letterOnlyRegex.match(prenom).hasMatch()) {
        qDebug() << "Invalid 'prenom'. It must contain only letters.";
        return false;
    }

    if (!letterOnlyRegex.match(type).hasMatch()) {
        qDebug() << "Invalid 'type'. It must contain only letters.";
        return false;
    }

    if (!letterOnlyRegex.match(competance).hasMatch()) {
        qDebug() << "Invalid 'competance'. It must contain only letters.";
        return false;
    }

    QSqlQuery query;
    QString res = QString::number(id);
    query.prepare("INSERT INTO staff (ID, NOM, PRENOM, TYPE, COMPETANCE) "
                  "VALUES (:id, :nom, :prenom , :type , :competance)");
    query.bindValue(":id", res);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":type", type);
    query.bindValue(":competance", competance);

    return query.exec();
}

bool staff::supprimer(int idd)
{
    if (idd <= 0) {
        qDebug() << "Erreur : L'ID doit être un entier positif.";
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM staff WHERE ID = :id");
    query.bindValue(":id", idd);

    // Debug: Log query preparation
    qDebug() << "Executing DELETE query with ID:" << idd;

    if (!query.exec()) {
        qDebug() << "Erreur lors de la suppression :";
        return false;
    }

    // Debug: Check rows affected
    int rowsAffected = query.numRowsAffected();
    qDebug() << "Rows affected by DELETE query:" << rowsAffected;

    if (rowsAffected == 0) {
        qDebug() << "Aucune ligne supprimée. ID inexistant : " << idd;
        return false;
    }

    return true;
}





bool staff::rechercher(int id)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM staff WHERE ID = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        nom = query.value("NOM").toString();
        prenom = query.value("PRENOM").toString();
        type = query.value("TYPE").toString();
        competance = query.value("COMPETANCE").toString();
        return true;
    }
    return false;
}

bool staff::modifier()
{
    QSqlQuery query;
    query.prepare("UPDATE staff SET NOM = :nom, PRENOM = :prenom, TYPE = :type, COMPETANCE = :competance WHERE ID = :id");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":type", type);
    query.bindValue(":competance", competance);
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* staff::filtrer(const QString& column, const QString& value)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;

    QString queryString;

    if (column == "ID" && !value.isEmpty()) {
        queryString = "SELECT * FROM staff WHERE id = :value";
        query.prepare(queryString);
        query.bindValue(":value", value);
    } else if (!value.isEmpty()) {
        queryString = QString("SELECT * FROM staff WHERE %1 LIKE :value").arg(column);
        query.prepare(queryString);
        query.bindValue(":value", "%" + value + "%");
    } else {
        queryString = "SELECT * FROM staff";
        query.prepare(queryString);
    }

    if (query.exec()) {
        model->setQuery(query);

        model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
        model->setHeaderData(1, Qt::Horizontal, QObject::tr("NOM"));
        model->setHeaderData(2, Qt::Horizontal, QObject::tr("PRENOM"));
        model->setHeaderData(3, Qt::Horizontal, QObject::tr("TYPE"));
        model->setHeaderData(4, Qt::Horizontal, QObject::tr("COMPETANCE"));
    } else {
    }

    return model;
}

QSqlQueryModel* staff::trier(const QString& colonne, const QString& ordre)
{
    QSqlQueryModel* model = new QSqlQueryModel();

    QString query = QString("SELECT * FROM staff ORDER BY %1 %2").arg(colonne, ordre);
    model->setQuery(query);

    return model;
}

