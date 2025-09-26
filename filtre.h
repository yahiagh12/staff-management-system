#ifndef FILTRE_H
#define FILTRE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Filtre {
public:
    Filtre();

    // إعداد معايير الفلترة
    void setId(int id);
    void setNomAgence(const QString &nomAgence);
    void setContact(const QString &contact);
    void setNiveauPermission(int niveauPermission);

    // تنفيذ عملية الفلترة
    QSqlQueryModel* appliquerFiltre();

private:
    int id;
    QString nomAgence;
    QString contact;
    int niveauPermission;
};

#endif // FILTRE_H

