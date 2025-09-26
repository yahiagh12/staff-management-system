#include "filtre.h"
#include <QDebug>
#include <QSqlError>


Filtre::Filtre() : id(-1), niveauPermission(-1), nomAgence(""), contact("") {}

void Filtre::setId(int id) {
    this->id = id;
}

void Filtre::setNomAgence(const QString &nomAgence) {
    this->nomAgence = nomAgence;
}

void Filtre::setContact(const QString &contact) {
    this->contact = contact;
}

void Filtre::setNiveauPermission(int niveauPermission) {
    this->niveauPermission = niveauPermission;
}

QSqlQueryModel* Filtre::appliquerFiltre() {
    QSqlQuery query;
    QString queryString = "SELECT * FROM \"SECURITY\" WHERE 1=1";

    // إضافة شروط الفلترة بناءً على القيم المدخلة
    if (id != -1) {
        queryString += " AND id = :id";
    }

    if (!nomAgence.isEmpty()) {
        queryString += " AND nom_agence LIKE :nomAgence";
    }

    if (!contact.isEmpty()) {
        queryString += " AND contact LIKE :contact";
    }

    if (niveauPermission != -1) {
        queryString += " AND niveau_permission = :niveauPermission";
    }

    // إعداد الاستعلام
    query.prepare(queryString);

    // ربط القيم
    if (id != -1) {
        query.bindValue(":id", id);
    }

    if (!nomAgence.isEmpty()) {
        query.bindValue(":nomAgence", "%" + nomAgence + "%");
    }

    if (!contact.isEmpty()) {
        query.bindValue(":contact", "%" + contact + "%");
    }

    if (niveauPermission != -1) {
        query.bindValue(":niveauPermission", niveauPermission);
    }

    // تنفيذ الاستعلام والتحقق من النتيجة
    if (query.exec()) {
        QSqlQueryModel *model = new QSqlQueryModel();
        model->setQuery(query);
        return model;
    } else {
        qDebug() << "خطأ أثناء تنفيذ الاستعلام:" << query.lastError();
        return nullptr;
    }
}

