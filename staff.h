#ifndef STAFF_H
#define STAFF_H

#include <QString>
#include <QSqlQueryModel>
#include <QSqlQuery>

class staff {
public:
    staff();
    staff(QString nom, QString prenom, QString type, QString competance, int id);

    QString get_nom();
    QString get_prenom();
    int get_id();
    QString get_type();
    QString get_competance();

    QSqlQueryModel* afficher();
    bool ajouter();
    bool supprimer(int idd);
    bool rechercher(int id);
    bool modifier();
    QSqlQueryModel* filtrer(const QString& column, const QString& value);
    QSqlQueryModel* trier(const QString& colonne, const QString& ordre);

private:
    QString nom, prenom, type, competance;
    int id;
};

#endif // STAFF_H
