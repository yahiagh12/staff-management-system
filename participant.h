#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDebug>

class Participant
{
public:
    Participant();
    Participant(int id, const QString &nom, const QString &prenom, int cin, const QString &categorie, const QString &mail, const QString &numt);

    // Getters
    QString getNom() const;
    QString getPrenom() const;
    int getId() const;
    int getCin() const;
    QString getCategorie() const;
    QString getMail() const;
    QString getNumt() const;
    QSqlQueryModel* rechercher(int id, const QString &nom);

    // CRUD Operations
    bool ajouter();
    QSqlQueryModel* afficher();
    bool supprimer(int id);

    bool modifier(int id);

private:
    int m_id;
    QString m_nom;
    QString m_prenom;
    int m_cin;
    QString m_categorie;
    QString m_mail;
    QString m_numt;
};

#endif // PARTICIPANT_H
