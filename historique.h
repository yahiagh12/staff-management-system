#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Historique {
public:
    Historique(); // Constructor
    Historique(QString operation, QString details); // Constructor with parameters

    // Getters and Setters
    QString getOperation() const;
    QString getDetails() const;

    void setOperation(const QString &operation);
    void setDetails(const QString &details);

    // Database methods
    bool ajouterHistorique(); // Add a new record to the database
    QSqlQueryModel *afficherHistorique(); // Display all records from the database

private:
    QString operation;
    QString details;
};

#endif // HISTORIQUE_H
