#ifndef SPONSO_H
#define SPONSO_H
#include<QString>
#include<QSqlQuery>
#include<QSqlQueryModel>
#include<QDebug>

class sponso
{
public:
    //constructeurs
    sponso();
    sponso(int id, const QString &nom, const QString &type, double montant,
           const QString &publicite, const QString &adresse_mail, const QString &type_contribution);

    //getters
    int get_ID()const;
    QString getNom()const;
    QString getType()const;
    double getMontant()const;
    QString getType_Contribution()const;
    QString getPublicite()const;
    QString getAdresse_mail()const;
    QSqlQueryModel* rechercher(int id, const QString &nom);

    //CRUD operation
    bool ajouter();

    bool supprimer(int id);
    bool modifier (int id);
    QSqlQueryModel* afficher();
private:
    int m_id ;
    QString m_nom ;
    QString m_type;
    QString m_type_contribution;
    QString m_publicite;
    QString m_adresse_mail;
    double m_montant;
};

#endif // SPONSO_H
