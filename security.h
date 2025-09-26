#ifndef SECURITY_H
#define SECURITY_H
#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Security {
private:
    int id;
    QString nomAgence;
    QString contact;
    int niveauPermission;

public:
    Security();
    Security(int id, QString nomAgence, QString contact, int niveauPermission);

    int getid() const;
    QString getNomAgence() const;
    QString getContact() const;
    int getNiveauPermission() const;

    void setId(int id);
    void setNomAgence(QString nomAgence);
    void setContact(QString contact);
    void setNiveauPermission(int niveauPermission);

    bool ajouter();
    bool supprimer(int id);
    bool modifier(int id, QString nomAgence, QString contact, int niveauPermission);
    QSqlQueryModel *afficher();
};

#endif // SECURITY_H
