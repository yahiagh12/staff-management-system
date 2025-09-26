#include "connexion.h"

Connexion::Connexion()
{

}

bool Connexion::ouvrirConnexion()
{bool test=false;
    QSqlDatabase db=QSqlDatabase::addDatabase("QODBC");

    db.setDatabaseName("Source_Projet1A");
    db.setUserName("yahia");
    db.setPassword("yaya");
    if (db.open())
        test=true;





    return  test;
}
