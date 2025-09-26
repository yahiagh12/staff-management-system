#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "staff.h"
#include <QMessageBox>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include "security.h"
#include "historique.h"
#include "filter.h"
#include "email.h"
#include <QPrinter>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "sponso.h"
#include <QMessageBox>
#include <QSqlError>
#include <QDebug>
#include <QSql>
#include <vector>
#include<QFileDialog>
#include "connexion.h"
#include<QScreen>
#include <QPrinter>
#include <QPainter>
#include <QPrintDialog>
#include <QSqlQuery>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "participant.h"
#include <QMessageBox>
#include <QSqlError>
#include <QDebug>
#include <QSql>
#include <vector>
#include<QFileDialog>
#include<QScreen>
#include <QPrinter>
#include <QPrintDialog>
#include <QPainter>
#include <QTextDocument>
#include <QPdfWriter>
#include "evennement.h"




int sortByNomState = 0;
int sortByPrenomState = 0;
int sortBycinState = 0;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->lineEdit_id->setValidator(new QIntValidator(0, 99999999, this));

    ui->staffV->setModel(tmpstaff.afficher());





    connect(ui->pb_confirmer, &QPushButton::clicked, this, &MainWindow::on_pb_confirmer_clicked);
    connect(ui->filterButton, &QPushButton::clicked, this, &MainWindow::on_pb_filter_clicked);
    connect(ui->showAllButton, &QPushButton::clicked, this, &MainWindow::on_showAllButton_clicked);
    connect(ui->pb_generatePdf, &QPushButton::clicked, this, &MainWindow::generatePdf);
    connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::captureEcran);
    connect(ui->pb_sorter, &QPushButton::clicked, this, &MainWindow::on_pb_sorter_clicked);

    connect(ui->modifierbutton, &QPushButton::clicked, this, &MainWindow::on_pb_modifier_clicked);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::on_pb_ajouter_clicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::on_pushButton_2_clicked);
    connect(ui->pushButton_imprimer, &QPushButton::clicked, this, &MainWindow::on_pushButton_imprimer_clicked);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &MainWindow::on_pushButton_4_clicked);

    ui->lineEdit_id_3->setValidator(new QIntValidator(0 ,99999999, this));
    ui->lineEdit_montant_3->setValidator(new QDoubleValidator(0, 10000000000, 2, this));
    ui->tabsponso->setModel(tmpsponso.afficher());


    connect(ui->modifierbutton, &QPushButton::clicked, this, &MainWindow::on_pb_modifier_clicked);
    connect(ui->tricin, &QPushButton::clicked, this, &MainWindow::on_tricin_clicked);
    connect(ui->trinom, &QPushButton::clicked, this, &MainWindow::on_trinom_clicked);
    connect(ui->triprenom , &QPushButton::clicked, this, &MainWindow::on_trinom_clicked);
    connect(ui->pushButton_id , &QPushButton::clicked, this, &MainWindow::on_pushButton_id_clicked);
    connect(ui->pushButton_nom , &QPushButton::clicked, this, &MainWindow::on_pushButton_id_clicked);
    connect(ui->pushButton_cap , &QPushButton::clicked, this, &MainWindow::on_pushButton_cap_clicked);
    connect(ui->pb_print , &QPushButton::clicked, this, &MainWindow::on_pb_print_clicked);
    connect(ui->pb_pdf , &QPushButton::clicked, this, &MainWindow::on_pb_pdf_clicked);

    ui->lineEdit_id->setValidator(new QIntValidator(0, 99999999, this));
    ui->lineEdit_cin_3->setValidator(new QIntValidator(0, 99999999, this));

        // Affichage initial des données
    ui->tabparticipant->setModel(tmpparticipant.afficher());


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_ajouter_clicked()
{
    int id = ui->lineEdit_id->text().toInt();
    QString nom = ui->lineEdit_nom->text();
    QString prenom = ui->lineEdit_prenom->text();
    QString type = ui->lineEdit_type->text();
    QString competance = ui->lineEdit_competance->text();

    staff s(nom, prenom, type, competance, id);
    bool test = s.ajouter();

    if (test) {
        ui->staffV->setModel(tmpstaff.afficher()); // Refresh table
        QMessageBox::information(nullptr, QObject::tr("Ajouter un membre staff"),
                                 QObject::tr("Membre ajouté.\nClick Cancel to exit."),
                                    QMessageBox::Cancel);
    } else {
        QMessageBox::critical(nullptr, QObject::tr("Ajouter un étudiant"),
                              QObject::tr("Erreur !.\nClick Cancel to exit."),
                              QMessageBox::Cancel);
    }
}



void MainWindow::on_pb_supprimer_clicked()
{
    QString inputText = ui->lineEdit_id->text().trimmed();
    qDebug() << "Input from lineEdit_id:" << inputText;

    if (inputText.isEmpty()) {
        QMessageBox::warning(this, tr("Erreur"), tr("Veuillez entrer un ID."));
        return;
    }

    bool ok;
    int id = inputText.toInt(&ok);
    qDebug() << "Converted ID:" << id << ", Conversion Success:" << ok;

    if (!ok || id <= 0) {
        QMessageBox::warning(this, tr("Erreur"), tr("ID invalide."));
        return;
    }

    bool test = tmpstaff.supprimer(id);
    if (test) {
        ui->staffV->setModel(tmpstaff.afficher());
        QMessageBox::information(this, tr("Succès"), tr("Membre supprimé avec succès."));
    } else {
        QMessageBox::critical(this, tr("Échec"), tr("ID introuvable."));
    }
}




void MainWindow::on_pb_modifier_clicked()
{
    int id = ui->lineEdit_id->text().toInt();

    if (id == 0) {
        QMessageBox::warning(this, tr("Modifier un staff"), tr("Veuillez saisir un ID valide."));
        return;
    }

    if (tmpstaff.rechercher(id)) {
        ui->lineEdit_nom->setText(tmpstaff.get_nom());
        ui->lineEdit_prenom->setText(tmpstaff.get_prenom());
        ui->lineEdit_type->setText(tmpstaff.get_type());
        ui->lineEdit_competance->setText(tmpstaff.get_competance());
    } else {
        QMessageBox::critical(this, tr("Modifier un staff"), tr("ID introuvable !"));
    }
}

void MainWindow::on_pb_confirmer_clicked()
{
    int id = ui->lineEdit_id->text().toInt();
    QString nom = ui->lineEdit_nom_3->text();
    QString prenom = ui->lineEdit_prenom_3->text();
    QString type = ui->lineEdit_type_3->text();
    QString competance = ui->lineEdit_competance_3->text();

    staff s(nom, prenom, type, competance, id);

    if (s.modifier()) {
        ui->staffV->setModel(tmpstaff.afficher()); // Refresh table
        QMessageBox::information(this, tr("Modifier un staff"), tr("Modification réussie."));
    } else {
        QMessageBox::critical(this, tr("Modifier un staff"), tr("Erreur lors de la modification."));
    }
}

void MainWindow::on_pb_filter_clicked()
{
    QString column = ui->filterComboBox->currentText();
    QString value = ui->filterLineEdit->text();

    if (value.isEmpty()) {
        QMessageBox::warning(this, tr("Filtrage"), tr("Veuillez entrer une valeur pour filtrer."));
        return;
    }

    QSqlQueryModel *filteredModel = tmpstaff.filtrer(column, value);

    if (filteredModel->rowCount() == 0) {
        QMessageBox::information(this, tr("Filtrage"), tr("Aucun résultat trouvé."));
    }

    ui->staffV->setModel(filteredModel);
}

void MainWindow::on_showAllButton_clicked()
{
    QSqlQueryModel *allModel = tmpstaff.afficher();

    if (allModel && allModel->rowCount() == 0) {
        QMessageBox::information(this, tr("Show All"), tr("Aucun résultat trouvé."));
    }

    ui->staffV->setModel(allModel);
}


void MainWindow::generatePdf()
{
    QSqlQueryModel *model = dynamic_cast<QSqlQueryModel*>(ui->staffV->model());

    if (!model) {
        QMessageBox::warning(this, tr("PDF Generation"), tr("The model is not a valid QSqlQueryModel."));
        return;
    }

    if (model->rowCount() == 0) {
        QMessageBox::warning(this, tr("PDF Generation"), tr("No data to generate PDF."));
        return;
    }

    QString filePath = QFileDialog::getSaveFileName(this, tr("Save PDF"), "", tr("PDF Files (*.pdf)"));

    if (filePath.isEmpty()) {
        return;
    }

    QPdfWriter writer(filePath);
    writer.setPageSize(QPagedPaintDevice::A4);
    writer.setResolution(300);

    QPainter painter(&writer);
    if (!painter.isActive()) {
        QMessageBox::critical(this, tr("PDF Generation"), tr("Failed to create PDF writer."));
        return;
    }

    QFont font("Arial", 8);
    painter.setFont(font);

    painter.drawText(100, 50, "Staff List");

    QStringList headers = {"ID", "Nom", "Prénom", "Type", "Compétence"};
    QVector<int> columnWidths(headers.size(), 0);

    for (int col = 0; col < headers.size(); ++col) {
        columnWidths[col] = painter.fontMetrics().width(headers[col]) + 20;
        for (int row = 0; row < model->rowCount(); ++row) {
            QString cellText = model->data(model->index(row, col)).toString();
            int textWidth = painter.fontMetrics().width(cellText) + 20;
            columnWidths[col] = qMax(columnWidths[col], textWidth);
        }
    }

    int xOffset = 100;
    int yOffset = 100;
    int rowHeight = 50;
    int headerHeight = 60;
    int tableWidth = std::accumulate(columnWidths.begin(), columnWidths.end(), 0);

    painter.setBrush(Qt::lightGray);
    painter.drawRect(xOffset, yOffset, tableWidth, headerHeight);

    int currentX = xOffset;
    for (int i = 0; i < headers.size(); ++i) {
        painter.drawText(currentX + 10, yOffset + 35, headers[i]);
        currentX += columnWidths[i];
    }

    yOffset += headerHeight;

    for (int row = 0; row < model->rowCount(); ++row) {
        currentX = xOffset;
        painter.setBrush(Qt::NoBrush);
        for (int column = 0; column < model->columnCount(); ++column) {
            QString data = model->data(model->index(row, column)).toString();
            painter.drawRect(currentX, yOffset, columnWidths[column], rowHeight);
            painter.drawText(currentX + 10, yOffset + 30, data);
            currentX += columnWidths[column];
        }
        yOffset += rowHeight;

        if (yOffset + rowHeight > writer.height()) {
            painter.end();
            writer.newPage();
            painter.begin(&writer);
            yOffset = 100;
            currentX = xOffset;
            painter.setBrush(Qt::lightGray);
            painter.drawRect(xOffset, yOffset, tableWidth, headerHeight);
            for (int i = 0; i < headers.size(); ++i) {
                painter.drawText(currentX + 10, yOffset + 35, headers[i]);
                currentX += columnWidths[i];
            }
            yOffset += headerHeight;
        }
    }

    painter.end();
    QMessageBox::information(this, tr("PDF Generation"), tr("PDF file saved successfully."));
}

void MainWindow::captureEcran()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save Screenshot"), "", tr("Images (*.png *.jpg *.bmp)"));

    if (filePath.isEmpty()) {
        return;
    }

    QPixmap screenshot = ui->staffV->grab();


    if (screenshot.save(filePath)) {
        QMessageBox::information(this, tr("Capture d'écran"), tr("Screenshot saved successfully at:\n%1").arg(filePath));
    } else {
        QMessageBox::critical(this, tr("Capture d'écran"), tr("Failed to save the screenshot."));
    }
}

void MainWindow::on_pb_sorter_clicked()
{
    QString colonne = ui->sortComboBox->currentText();
    QString ordre = ui->orderComboBox->currentText();

    if (colonne.isEmpty() || ordre.isEmpty()) {
        QMessageBox::warning(this, tr("Tri"), tr("Veuillez sélectionner une colonne et un ordre de tri."));
        return;
    }

    QSqlQueryModel* sortedModel = tmpstaff.trier(colonne, ordre);

    if (sortedModel->rowCount() == 0) {
        QMessageBox::information(this, tr("Tri"), tr("Aucun résultat trouvé."));
    }

    ui->staffV->setModel(sortedModel);
}






void MainWindow::on_pb_ajouter2_clicked()
{
    int id = ui->id2->text().toInt();
       QString nomAgence = ui->nom2->text().trimmed();
       QString contact = ui->contact2->text().trimmed();
       int niveauPermission = ui->spinBox2->value();

       if (id == 0 || nomAgence.isEmpty() || contact.isEmpty()) {
           QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs avant d'ajouter.");
           return;
       }

       Security sec(id, nomAgence, contact, niveauPermission);
       bool test = sec.ajouter();

       if (test) {
           ui->tableSecurite->setModel(tmpSecurity.afficher());
           QMessageBox::information(this, "Ajouter une sécurité", "Enregistrement ajouté avec succès.");

           // تسجيل العملية في جدول historique
           Historique histo;
           histo.setOperation("Ajout");
           histo.setDetails("Ajout d'une sécurité avec ID: " + QString::number(id));
           if (!histo.ajouterHistorique()) {
               qDebug() << "Erreur lors de l'ajout au historique.";
           }

           // تنظيف الحقول
           ui->id2->clear();
           ui->nom2->clear();
           ui->contact2->clear();
           ui->spinBox2->setValue(0);
       } else {
           QMessageBox::critical(this, "Erreur", "Erreur lors de l'ajout.");
       }
}

void MainWindow::on_pb_modifier2_clicked()
{
    int id = ui->id_2->text().toInt();
        QString nomAgence = ui->nom_3->text().trimmed();
        QString contact = ui->contact_2->text().trimmed();
        int niveauPermission = ui->spinBox_2->value();

        if (id == 0 || nomAgence.isEmpty() || contact.isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs avant de modifier.");
            return;
        }

        bool test = tmpSecurity.modifier(id, nomAgence, contact, niveauPermission);

        if (test) {
            ui->tableSecurite->setModel(tmpSecurity.afficher());
            QMessageBox::information(this, "Modifier une sécurité", "Enregistrement modifié avec succès.");

            // تسجيل العملية في جدول historique
            Historique histo;
            histo.setOperation("Modification");
            histo.setDetails("Modification de la sécurité avec ID: " + QString::number(id));
            if (!histo.ajouterHistorique()) {
                qDebug() << "Erreur lors de l'ajout au historique.";
            }
        } else {
            QMessageBox::critical(this, "Erreur", "ID non trouvé ou erreur lors de la modification.");
}


}





void MainWindow::on_pb_afficherhistorique2_clicked()
{
    ui->tableHistorique->setModel(tmpHistorique.afficherHistorique());
       QMessageBox::information(this, "Historique", "Historique mis à jour.");
   }

   void MainWindow::generatePDF(const QString &filename, const QString &destinataire, const QString &objet, const QString &corps) {
       QPdfWriter pdfWriter(filename);
       pdfWriter.setPageSize(QPageSize(QPageSize::A4));
       pdfWriter.setResolution(300);
       QPainter painter(&pdfWriter);

       if (!painter.isActive()) {
           qDebug() << "Failed to open PDF for writing.";
           return;
       }

       QString content = QString("De: Votre Email\nÀ: %1\nObjet: %2\n\nMessage:\n%3\n\nDate: %4")
                             .arg(destinataire)
                             .arg(objet)
                             .arg(corps)
                             .arg(QDateTime::currentDateTime().toString("dd-MM-yyyy hh:mm:ss"));

       painter.drawText(100, 100, content);  // كتابة النص في الملف
       painter.end();
}

   void MainWindow::generateWord(const QString &fileName, const QString &destinataire, const QString &objet, const QString &corps) {
       QTextDocument doc;

       QString content = QString("De: Votre Email\n"
                                 "À: %1\n"
                                 "Objet: %2\n"
                                 "Message: %3\n"
                                 "Date: %4")
                             .arg(destinataire)
                             .arg(objet)
                             .arg(corps)
                             .arg(QDateTime::currentDateTime().toString());

       doc.setPlainText(content);

       // Utiliser QPrinter pour enregistrer en fichier Word (RTF ou PDF si nécessaire)
       QPrinter printer(QPrinter::PrinterMode::HighResolution);
       printer.setOutputFormat(QPrinter::NativeFormat); // Peut être modifié selon les besoins
       printer.setOutputFileName(fileName);

       // Imprimer le document sur le fichier
       doc.print(&printer);
   }




   void MainWindow::on_pb_generer2_clicked()
   {
       QString destinataire = ui->lineEdit_destinataire->text().trimmed();
       QString objet = ui->lineEdit_objet->text().trimmed();
       QString corps = ui->textEdit_corps->toPlainText().trimmed();

       if (destinataire.isEmpty() || objet.isEmpty() || corps.isEmpty()) {
           QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs pour générer le fichier.");
           return;
       }

       QString pdfFilename = QFileDialog::getSaveFileName(this, "Enregistrer le fichier PDF", "", "PDF Files (*.pdf)");
       if (!pdfFilename.isEmpty()) {
           generatePDF(pdfFilename, destinataire, objet, corps);
       }

       QString wordFilename = QFileDialog::getSaveFileName(this, "Enregistrer le fichier Word", "", "Word Files (*.docx)");
       if (!wordFilename.isEmpty()) {
           generateWord(wordFilename, destinataire, objet, corps);
       }

       QMessageBox::information(this, "Succès", "Les fichiers PDF et Word ont été générés avec succès.");
   }




void MainWindow::on_appliquerFiltre2_clicked()
{
    Filtre filtre;

            // قراءة القيم المدخلة
            if (!ui->lineEdit_idFiltre2->text().isEmpty()) {
                filtre.setId(ui->lineEdit_idFiltre2->text().toInt());
            }

            filtre.setNomAgence(ui->lineEdit_nomAgenceFiltre->text());
            filtre.setContact(ui->lineEdit_contactFiltre->text());
            if (!ui->spinBox_niveauFiltre->text().isEmpty()) {
                filtre.setNiveauPermission(ui->spinBox_niveauFiltre->text().toInt());
            }

            // تطبيق الفلترة
            QSqlQueryModel *model = filtre.appliquerFiltre();

            if (model) {
                ui->tableView2->setModel(model); // عرض النتائج في الجدول
                QMessageBox::information(this, "نجاح", "تم تطبيق الفلترة بنجاح!");
            } else {
                QMessageBox::critical(this, "خطأ", "حدث خطأ أثناء تطبيق الفلترة.");
            }
     }


void MainWindow::on_pb_supprimer2_clicked()
{
    int id = ui->id_3->text().toInt();
       bool test = tmpSecurity.supprimer(id);

       if (test) {
           ui->tableSecurite->setModel(tmpSecurity.afficher());
           QMessageBox::information(this, "Supprimer une sécurité", "Enregistrement supprimé avec succès.");

           // تسجيل العملية في جدول historique
           Historique histo;
           histo.setOperation("Suppression");
           histo.setDetails("Suppression de la sécurité avec ID: " + QString::number(id));
           if (!histo.ajouterHistorique()) {
               qDebug() << "Erreur lors de l'ajout au historique.";
           }
       } else {
           QMessageBox::critical(this, "Erreur", "Erreur lors de la suppression.");
       }
}

void MainWindow::on_pb_envoyerEmail2_clicked()
{
    qDebug() << "Début de l'envoi de l'e-mail";

       QString destinataire = ui->lineEdit_destinataire->text().trimmed();
       QString objet = ui->lineEdit_objet->text().trimmed();
       QString corps = ui->textEdit_corps->toPlainText().trimmed();

       if (destinataire.isEmpty() || objet.isEmpty() || corps.isEmpty()) {
           QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs pour envoyer l'e-mail.");
           qDebug() << "Champs vides - e-mail non envoyé";
           return;
       }

       qDebug() << "Préparation pour l'envoi de l'e-mail";
       int result = mailer::sendEmail(destinataire, objet, corps); // Utilisation de mailer::sendEmail

       if (result == 0) {
           qDebug() << "E-mail envoyé avec succès !";
           QMessageBox::information(this, "E-mail", "E-mail envoyé avec succès !");
           ui->lineEdit_destinataire->clear();
           ui->lineEdit_objet->clear();
           ui->textEdit_corps->clear();
       } else {
           qDebug() << "Échec de l'envoi de l'e-mail.";
           QMessageBox::critical(this, "Erreur", "Échec de l'envoi de l'e-mail. Veuillez vérifier les informations.");
       }

       qDebug() << "Fin de la fonction on_pb_envoyerEmail_clicked";

}


void MainWindow::on_modifierbutton_clicked()
{
    int id = ui->lineEdit_id_3->text().toInt();
        QString nom = ui->lineEdit_nom_3->text().trimmed();
        QString type = ui->lineEdit_type_3->text();
        double montant= ui->lineEdit_montant_3->text().toDouble();
        QString publicite = ui->lineEdit_publicite_3->text();
        QString adresse_mail = ui->lineEdit_adresse_mail_3->text();
        QString type_contribution = ui->lineEdit_type_contribution_3->text();

        // Create a Participant object with updated data
        sponso s(id, nom, type, montant, publicite, adresse_mail, type_contribution);

        // Attempt to update the participant record
        bool test = s.modifier(id);
        if (test)
        {
            ui->tabsponso->setModel(tmpsponso.afficher()); // Refresh the table view
            QMessageBox::information(this, QObject::tr("Modifier un sponsor"),
                                     QObject::tr("Sponso modifié avec succès."),
                                     QMessageBox::Ok);
        }
        else
        {
            QMessageBox::critical(this, QObject::tr("Modifier un sponso"),
                                  QObject::tr("Erreur lors de la modification du sponsor."),
                                  QMessageBox::Ok);
        }

}

void MainWindow::on_pushButton_imprimer_clicked()
{
    QPrinter printer(QPrinter::HighResolution);
       printer.setOutputFormat(QPrinter::NativeFormat);  // Native format for direct printing
       printer.setPageSize(QPrinter::A4);  // Set paper size to A4

       // Optionally, use a print dialog to let the user select a printer
       QPrintDialog printDialog(&printer, this);
       if (printDialog.exec() != QDialog::Accepted) {
           return;  // Exit if no printer is selected
       }

       // Create the painter to paint on the printer
       QPainter painter;
       if (!painter.begin(&printer)) {
           QMessageBox::critical(this, "Printing Error", "Failed to start printing.");
           return;
       }

       // Set up a simple font for the content
       painter.setFont(QFont("Arial", 12));
       int y = 100;  // Starting Y position for text

       // Print header
       painter.drawText(100, y, "Sponsor Report");
       y += 30;

       // Draw table headers
       painter.drawText(100, y, "ID");
       painter.drawText(600, y, "Nom");
       painter.drawText(1100, y, "Type");
       painter.drawText(1600, y, "Type Contribution");
       painter.drawText(2500, y, "Publicite");
       painter.drawText(3000, y, "Adresse Mail");
       painter.drawText(3800, y, "Montant");
       y += 250;

       // Query to get sponsor data
       QSqlQuery query("SELECT ID, NOM, TYPE, TYPE_CONTRIBUTION, PUBLICITE, ADRESSE_MAIL, MONTANT FROM sponso");

       // Print the sponsor data
       while (query.next()) {
           int id = query.value(0).toInt();
           QString nom = query.value(1).toString();
           QString type = query.value(2).toString();
           QString typeContribution = query.value(3).toString();
           QString publicite = query.value(4).toString();
           QString adresseMail = query.value(5).toString();
           double montant = query.value(6).toDouble();

           // Print each row
           painter.drawText(100, y, QString::number(id));
           painter.drawText(600, y, nom);
           painter.drawText(1100, y, type);
           painter.drawText(1600, y, typeContribution);
           painter.drawText(2100, y, publicite);
           painter.drawText(2600, y, adresseMail);
           painter.drawText(3500, y, QString::number(montant));
           y += 250;

           // If the content exceeds the page height, add a new page
           if (y > printer.pageRect().bottom()) {
               painter.end();
               printer.newPage();
               painter.begin(&printer);
               y = 100;  // Reset position for the next page
           }
       }

       // End the painter
       painter.end();

       // Notify the user
       QMessageBox::information(this, "Success", "The report has been sent to the printer.");
}

void MainWindow::on_pushButton_2_clicked()
{
    int id=ui->supline->text().toInt();
        if (id == 0) {
                QMessageBox::warning(this, "Validation", "Veuillez entrer un ID valide pour supprimer.");
                return;
            }

            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "Supprimer", "Êêtes-vous sûr de vouloir supprimer ce sponso ?",
                                          QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                bool test = tmpsponso.supprimer(id);

                if (test) {
                    // Rafraîchir l'affichage
                    ui->tabsponso->setModel(tmpsponso.afficher());
                    QMessageBox::information(nullptr, QObject::tr("Supprimer un sponso"),
                                             QObject::tr("Sponso supprimé avec succès."),
                                             QMessageBox::Ok);
                } else {
                    QMessageBox::critical(nullptr, QObject::tr("Supprimer un sponso"),
                                          QObject::tr("Erreur lors de la suppression du sponso."),
                                          QMessageBox::Ok);
                }
            }
}



void MainWindow::on_pushButton_4_clicked()
{
    // Capture the screenshot of the current screen
       QScreen *screen = QGuiApplication::primaryScreen();  // Get the primary screen
       if (!screen) {
           QMessageBox::critical(this, "Capture Error", "Unable to capture the screen.");
           return;
       }

       // Capture the entire screen or window (adjust the area as needed)
       QPixmap screenshot = screen->grabWindow(0);  // '0' means the whole screen, or you can use QWidget->winId() to capture a specific window

       // Open a file dialog to save the image
       QString filePath = QFileDialog::getSaveFileName(this, "Save Screenshot", "", "Images (*.png *.xpm *.jpg)");

       if (!filePath.isEmpty()) {
           // Save the screenshot to the selected path
           if (screenshot.save(filePath)) {
               QMessageBox::information(this, "Success", "Screenshot saved successfully.");
           } else {
               QMessageBox::critical(this, "Error", "Failed to save the screenshot.");
           }
       }
}



void MainWindow::on_pushButton_clicked()
{
    // Récupérer les valeurs des champs
       int id = ui->lineEdit_id_3->text().toInt();
       QString nom = ui->lineEdit_nom_3->text();
       QString prenom = ui->lineEdit_prenom_3->text();
       int cin = ui->lineEdit_cin_3->text().toInt();
       QString categorie = ui->lineEdit_categorie_3->text();
       QString mail = ui->lineEdit_mail_3->text();
       QString numt = ui->lineEdit_numt_3->text();

       /* Validation des données
       if (nom.isEmpty() || prenom.isEmpty() || categorie.isEmpty() || mail.isEmpty() || numt.isEmpty()) {
           QMessageBox::warning(this, "Validation", "Tous les champs doivent être remplis !");
           return;
       }*/

       /*if (!mail.contains("@") || !mail.contains(".")) {
           QMessageBox::warning(this, "Validation", "L'email doit être valide !");
           return;
       }*/

       // Création d'un objet Participant avec les données
       Participant p(id, nom, prenom, cin, categorie, mail, numt);
       bool test = p.ajouter();

       if (test) {
           // Rafraîchir l'affichage
           ui->tabparticipant->setModel(tmpparticipant.afficher());
           QMessageBox::information(nullptr, QObject::tr("Ajouter un participant"),
                                    QObject::tr("Participant ajouté avec succès."),
                                    QMessageBox::Ok);

           // Réinitialiser les champs
          /* ui->lineEdit_id->clear();
           ui->lineEdit_nom->clear();
           ui->lineEdit_prenom->clear();
           ui->lineEdit_cin->clear();
           ui->lineEdit_categorie->clear();
           ui->lineEdit_mail->clear();
           ui->lineEdit_numt->clear();*/
       } else {
           QMessageBox::critical(nullptr, QObject::tr("Ajouter un participant"),
                                 QObject::tr("Erreur lors de l'ajout du participant."),
                                 QMessageBox::Ok);
       }
}

void MainWindow::on_modifierbutton_2_clicked()
{
    int id = ui->lineEdit_id_3->text().toInt();
        QString nom = ui->lineEdit_nom_3->text();
        QString prenom = ui->lineEdit_prenom_3->text();
        int cin = ui->lineEdit_cin_3->text().toInt();
        QString categorie = ui->lineEdit_categorie_3->text();
        QString mail = ui->lineEdit_mail_3->text();
        QString numt = ui->lineEdit_numt_3->text();

        // Create a Participant object with updated data
        Participant p(id, nom, prenom, cin, categorie, mail, numt);

        // Attempt to update the participant record
        bool test = p.modifier(id);
        if (test)
        {
            ui->tabparticipant->setModel(tmpparticipant.afficher()); // Refresh the table view
            QMessageBox::information(this, QObject::tr("Modifier un participant"),
                                     QObject::tr("Participant modifié avec succès."),
                                     QMessageBox::Ok);
        }
        else
        {
            QMessageBox::critical(this, QObject::tr("Modifier un participant"),
                                  QObject::tr("Erreur lors de la modification du participant."),
                                  QMessageBox::Ok);
        }
}

void MainWindow::on_pb_ajouter_2_clicked()
{
    int id = ui->lineEdit_id_3->text().toInt();
        QString nom = ui->lineEdit_nom_3->text();
        QString prenom = ui->lineEdit_prenom_3->text();
        int cin = ui->lineEdit_cin_3->text().toInt();
        QString categorie = ui->lineEdit_categorie_3->text();
        QString mail = ui->lineEdit_mail_3->text();
        QString numt = ui->lineEdit_numt_3->text();

        /* Validation des données
        if (nom.isEmpty() || prenom.isEmpty() || categorie.isEmpty() || mail.isEmpty() || numt.isEmpty()) {
            QMessageBox::warning(this, "Validation", "Tous les champs doivent être remplis !");
            return;
        }*/

        /*if (!mail.contains("@") || !mail.contains(".")) {
            QMessageBox::warning(this, "Validation", "L'email doit être valide !");
            return;
        }*/

        // Création d'un objet Participant avec les données
        Participant p(id, nom, prenom, cin, categorie, mail, numt);
        bool test = p.ajouter();

        if (test) {
            // Rafraîchir l'affichage
            ui->tabparticipant->setModel(tmpparticipant.afficher());
            QMessageBox::information(nullptr, QObject::tr("Ajouter un participant"),
                                     QObject::tr("Participant ajouté avec succès."),
                                     QMessageBox::Ok);

            // Réinitialiser les champs
           /* ui->lineEdit_id->clear();
            ui->lineEdit_nom->clear();
            ui->lineEdit_prenom->clear();
            ui->lineEdit_cin->clear();
            ui->lineEdit_categorie->clear();
            ui->lineEdit_mail->clear();
            ui->lineEdit_numt->clear();*/
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Ajouter un participant"),
                                  QObject::tr("Erreur lors de l'ajout du participant."),
                                  QMessageBox::Ok);
        }
}


void MainWindow::on_pb_supprimer1_clicked()
{
    // Récupérer l'ID à supprimer
    int id = ui->supline->text().toInt();

    if (id == 0) {
        QMessageBox::warning(this, "Validation", "Veuillez entrer un ID valide pour supprimer.");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Supprimer", "Êêtes-vous sûr de vouloir supprimer ce participant ?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        bool test = tmpparticipant.supprimer(id);

        if (test) {
            // Rafraîchir l'affichage
            ui->tabparticipant->setModel(tmpparticipant.afficher());
            QMessageBox::information(nullptr, QObject::tr("Supprimer un participant"),
                                     QObject::tr("Participant supprimé avec succès."),
                                     QMessageBox::Ok);
        } else {
            QMessageBox::critical(nullptr, QObject::tr("Supprimer un participant"),
                                  QObject::tr("Erreur lors de la suppression du participant."),
                                  QMessageBox::Ok);
        }
    }
}

void MainWindow::sortTable(const QString &queryStr, int columnIndex, bool ascending) {
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;

    // Check if we are in neutral state (no sorting)
    if (columnIndex == -1) {
        // In neutral state, no sorting: just execute the query without ORDER BY
        if (query.exec(queryStr)) {
            model->setQuery(query);
            ui->tabparticipant->setModel(model); // Update the manager table without sorting
            ui->tabparticipant->setSortingEnabled(false); // Disable sorting temporarily
            QHeaderView *header = ui->tabparticipant->horizontalHeader();
            header->setSortIndicator(-1, Qt::SortOrder::AscendingOrder); // Clear the sort indicator
        } else {
            qDebug() << "Query failed: " << query.lastError().text();
        }
    } else {
        // Modify the query to include either ASC or DESC based on the ascending parameter
        QString orderByClause;
        if (ascending) {
            orderByClause = queryStr + " ASC";  // Ascending order
        } else {
            orderByClause = queryStr + " DESC"; // Descending order
        }

        // Execute the modified query and load the data into the model
        if (query.exec(orderByClause)) {
            model->setQuery(query);
            ui->tabparticipant->setModel(model); // Update the manager table with the sorted data

            // Enable sorting if not already enabled
            ui->tabparticipant->setSortingEnabled(true);

            // Set the sort indicator on the table header
            QHeaderView *header = ui->tabparticipant->horizontalHeader();
            header->setSortIndicator(columnIndex, ascending ? Qt::AscendingOrder : Qt::DescendingOrder);
        } else {
            qDebug() << "Sorting query failed: " << query.lastError().text();
            QMessageBox::critical(nullptr, QObject::tr("Erreur de tri"),
                                  QObject::tr("Le tri a échoué.\nVérifiez vos critères."), QMessageBox::Cancel);
        }
    }
}

void MainWindow::on_trinom_clicked()
{
    bool ascending = (sortByNomState == 0); // If 0, sort ascending; if 1, sort descending
    if (sortByNomState == 2) {  // Neutral state: no sorting
        QString queryStr = "SELECT * FROM participant"; // No ORDER BY to reset sorting
        sortTable(queryStr, -1, false); // No sorting indicator
    } else {
        QString queryStr = "SELECT * FROM participant ORDER BY NOM"; // Ensure ORDER BY is part of the query
        sortTable(queryStr, 1, ascending); // 1 is the column index for NOM_M
    }
    // Toggle state after sorting: 0 -> 1 -> 2 (Ascending -> Descending -> Neutral)
    sortByNomState = (sortByNomState + 1) % 3;
}




void MainWindow::on_tricin_clicked()
{
    bool ascending = (sortBycinState == 0); // Ascending if 0, descending if 1
    if (sortBycinState == 2) {  // Neutral state: no sorting
        QString queryStr = "SELECT * FROM participant"; // No ORDER BY to reset sorting
        sortTable(queryStr, -1, false); // No sorting indicator
    } else {
        QString queryStr = "SELECT * FROM participant ORDER BY CIN"; // Ensure ORDER BY is part of the query
        sortTable(queryStr, 3, ascending); // 5 is the column index for SPECIALITE_M
    }
    // Toggle state after sorting: 0 -> 1 -> 2 (Ascending -> Descending -> Neutral)
    sortBycinState = (sortBycinState + 1) % 3;
}

void MainWindow::on_pushButton_cap_clicked()
{
    // Capture the screenshot of the current screen
    QScreen *screen = QGuiApplication::primaryScreen();  // Get the primary screen
    if (!screen) {
        QMessageBox::critical(this, "Capture Error", "Unable to capture the screen.");
        return;
    }

    // Capture the entire screen or window (adjust the area as needed)
    QPixmap screenshot = screen->grabWindow(0);  // '0' means the whole screen, or you can use QWidget->winId() to capture a specific window

    // Open a file dialog to save the image
    QString filePath = QFileDialog::getSaveFileName(this, "Save Screenshot", "", "Images (*.png *.xpm *.jpg)");

    if (!filePath.isEmpty()) {
        // Save the screenshot to the selected path
        if (screenshot.save(filePath)) {
            QMessageBox::information(this, "Success", "Screenshot saved successfully.");
        } else {
            QMessageBox::critical(this, "Error", "Failed to save the screenshot.");
        }
    }
}

void MainWindow::on_pb_print_clicked()
{
    // Create a printer object
    QPrinter printer;

    // Open a print dialog
    QPrintDialog printDialog(&printer, this);
    if (printDialog.exec() == QDialog::Accepted) {
        // Print the content of the table or the UI
        QPainter painter(&printer);
        int y = 100; // Initial Y position for printing

        // Print a title
        painter.setFont(QFont("Arial", 14, QFont::Bold));
        painter.drawText(200, y, "Participant Data Printout");
        y += 50; // Move down

        // Print table headers
        painter.setFont(QFont("Arial", 10));
        painter.drawText(50, y, "ID");
        painter.drawText(150, y, "Nom");
        painter.drawText(300, y, "Prenom");
        painter.drawText(450, y, "CIN");
        painter.drawText(600, y, "Categorie");
        painter.drawText(750, y, "Mail");
        painter.drawText(900, y, "NumT");

        y += 30;

        // Fetch the data from the model
        QAbstractItemModel *model = ui->tabparticipant->model();

        for (int row = 0; row < model->rowCount(); ++row) {
            painter.drawText(50, y, model->data(model->index(row, 0)).toString());
            painter.drawText(150, y, model->data(model->index(row, 1)).toString());
            painter.drawText(300, y, model->data(model->index(row, 2)).toString());
            painter.drawText(450, y, model->data(model->index(row, 3)).toString());
            painter.drawText(600, y, model->data(model->index(row, 4)).toString());
            painter.drawText(750, y, model->data(model->index(row, 5)).toString());
            painter.drawText(900, y, model->data(model->index(row, 6)).toString());
            y += 30; // Move down for next row
        }

        QMessageBox::information(this, "Print", "Data printed successfully!");
    }
}

void MainWindow::on_pb_pdf_clicked()
{
    // Open a save file dialog to specify the output PDF file
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save PDF"), "", tr("PDF Files (*.pdf)"));

    if (filePath.isEmpty()) {
        QMessageBox::warning(this, tr("Export to PDF"), tr("No file selected."));
        return;
    }

    // Create a QPdfWriter object
    QPdfWriter pdfWriter(filePath);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setResolution(300);

    // Create a QPainter for drawing on the PDF
    QPainter painter(&pdfWriter);

    int y = 100; // Initial Y position for printing
    const int lineHeight = 150; // Line height for spacing

    // Title of the PDF
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(200, y, "Participant Database Export");
    y += 350; // Move down for table headers

    // Table Headers
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(50, y, "ID");
    painter.drawText(150, y, "Nom");
    painter.drawText(300, y, "Prenom");
    painter.drawText(450, y, "CIN");
    painter.drawText(600, y, "Categorie");
    painter.drawText(750, y, "Mail");
    painter.drawText(900, y, "NumT");
    y += lineHeight;

    // Fetch data from the database model
    QAbstractItemModel *model = ui->tabparticipant->model();

    if (!model) {
        QMessageBox::critical(this, tr("Export to PDF"), tr("Failed to retrieve table data."));
        return;
    }

    // Iterate through the rows and print data to the PDF
    painter.setFont(QFont("Arial", 10));
    for (int row = 0; row < model->rowCount(); ++row) {
        painter.drawText(50, y, model->data(model->index(row, 0)).toString());  // ID
        painter.drawText(150, y, model->data(model->index(row, 1)).toString()); // Nom
        painter.drawText(300, y, model->data(model->index(row, 2)).toString()); // Prenom
        painter.drawText(450, y, model->data(model->index(row, 3)).toString()); // CIN
        painter.drawText(600, y, model->data(model->index(row, 4)).toString()); // Categorie
        painter.drawText(750, y, model->data(model->index(row, 5)).toString()); // Mail
        painter.drawText(900, y, model->data(model->index(row, 6)).toString()); // NumT
        y += lineHeight;

        // Check if the page is full, and start a new page if necessary
        if (y > pdfWriter.height() - 100) {
            pdfWriter.newPage();
            y = 100; // Reset Y position for the new page
        }
    }

    // Finalize the painter and show a success message
    painter.end();
    QMessageBox::information(this, tr("Export to PDF"), tr("Database exported to PDF successfully."));
}

void MainWindow::on_pushButton_id_clicked()
{
    // Récupérer les valeurs des champs de recherche
    int id = ui->lineEdit_search_id->text().isEmpty() ? -1 : ui->lineEdit_search_id->text().toInt();
    QString nom = ui->lineEdit_search_nom->text();


    // Appeler la méthode de recherche
    QSqlQueryModel* model = tmpparticipant.rechercher( int(id), nom);

    if (model) {
        // Mettre à jour le tableau avec les résultats de la recherche
        ui->tabparticipant->setModel(model);
    } else {
        QMessageBox::critical(this, QObject::tr("Recherche"),
                              QObject::tr("Erreur lors de la recherche."),
                              QMessageBox::Ok);
    }
}


void MainWindow::on_pb_ajouter_4_clicked()
{
    // Récupération des valeurs des champs
    QString nom = ui->lineEdit_nom2->text();
    QString theme = ui->lineEdit_theme2->text();
    QString lieu = ui->lineEdit_lieu2->text();
    QString sponsors = ui->lineEdit_sponsors2->text();
    QString publicCible = ui->lineEdit_public2->text();
    QString type = ui->lineEdit_type2->text();
    double budget = ui->lineEdit_budget2->text().toDouble();
    QString programme = ui->textEdit2->toPlainText();

    // Contrôles de saisie
    if (nom.isEmpty() || theme.isEmpty() || lieu.isEmpty() || sponsors.isEmpty() || publicCible.isEmpty() || type.isEmpty() || programme.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs.");
        return;
    }

    // Vérifier que le budget est un nombre valide et positif
    if (budget <= 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un budget valide (supérieur à 0).");
        return;
    }

    // Création de l'objet Evennement
    evennement e(nom, theme, lieu, type, publicCible, sponsors, budget, programme);

    // Appel de la méthode d'ajout
    bool test = e.ajouter();
    if(test)
    {
        // Mise à jour de la table pour afficher le nouvel évènement
        ui->tabevennement->setModel(tmpevennement.afficher());  // Remplacement de tableevennement et rafraîchissement

        QMessageBox::information(nullptr, QObject::tr("Ajouter un évènement"),
                  QObject::tr("Évènement ajouté.\n"
                              "Click Cancel to exit."), QMessageBox::Cancel);
    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr("Ajouter un évènement"),
                  QObject::tr("Erreur lors de l'ajout !.\n"
                              "Click Cancel to exit."), QMessageBox::Cancel);
    }
}

void MainWindow::on_pb_modifier_2_clicked()
{
    // استرجاع المعلومات من واجهة المستخدم
    QString nom = ui->lineEdit_nom2->text();
    QString theme = ui->lineEdit_theme2->text();
    QString lieu = ui->lineEdit_lieu2->text();
    QString sponsors = ui->lineEdit_sponsors2->text();
    QString publicCible = ui->lineEdit_public2->text();
    QString type = ui->lineEdit_type2->text();
    double budget = ui->lineEdit_budget2->text().toDouble();
    QString programme = ui->textEdit2->toPlainText();

    // التحقق من صحة الإدخال
    if (nom.isEmpty() || theme.isEmpty() || lieu.isEmpty() || sponsors.isEmpty() ||
        publicCible.isEmpty() || type.isEmpty() || programme.isEmpty()) {
        QMessageBox::warning(this, tr("Modifier un événement"), tr("Veuillez remplir tous les champs."));
        return;
    }

    if (budget <= 0) {
        QMessageBox::warning(this, tr("Modifier un événement"), tr("Veuillez entrer un budget valide."));
        return;
    }

    // إنشاء كائن الحدث الجديد
    evennement e(nom, theme, lieu, type, publicCible, sponsors, budget, programme);

    // استدعاء دالة التعديل وتمرير الكائن "e"
    bool test = tmpevennement.modifier(e);

    if (test) {
        // تحديث عرض الجدول بعد التعديل
        ui->tabevennement->setModel(tmpevennement.afficher());
        QMessageBox::information(this, tr("Modifier un événement"),
                                 tr("Événement modifié avec succès."));
    } else {
        QMessageBox::critical(this, tr("Modifier un événement"),
                              tr("Erreur lors de la modification !"));
    }
}

void MainWindow::on_pb_button_clicked()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save Screenshot"), "", tr("Images (*.png *.jpg *.bmp)"));

    if (filePath.isEmpty()) {
        return;
    }

    QPixmap screenshot = ui->tabevennement->grab();


    if (screenshot.save(filePath)) {
        QMessageBox::information(this, tr("Capture d'écran"), tr("Screenshot saved successfully at:\n%1").arg(filePath));
    } else {
        QMessageBox::critical(this, tr("Capture d'écran"), tr("Failed to save the screenshot."));
    }

}

void MainWindow::on_pb_rechercher_clicked()
{
    // Récupérer la chaîne saisie dans le QLineEdit pour la recherche avancée
    QString searchText = ui->lineEdit_search->text();

    // Initialiser les variables pour chaque critère
    QString nom, theme, lieu, type,sponsors, publiccible,  programme;
    double budgetMin = -1, budgetMax = -1;

    // Analyser la chaîne pour extraire les critères
    QStringList filters = searchText.split(' ');  // Diviser par espace

    foreach (QString filter, filters) {
        QStringList keyValue = filter.split('=');  // Diviser en clé et valeur
        if (keyValue.size() == 2) {
            QString key = keyValue[0].trimmed();
            QString value = keyValue[1].trimmed();

            // Assigner la valeur en fonction de la clé
            if (key == "nom") {
                nom = value;
            } else if (key == "theme") {
                theme = value;
            } else if (key == "lieu") {
                lieu = value;
            } else if (key == "type") {
                type = value;
            } else if (key == "sponsors") {
                sponsors = value;
            } else if (key == "publiccible") {
                publiccible = value;
            } else if (key == "programme") {
                programme = value;
            } else if (key == "budgetMin") {
                budgetMin = value.toDouble();
            } else if (key == "budgetMax") {
                budgetMax = value.toDouble();
            }
        }
    }

    // Appeler la méthode de recherche avancée avec les critères extraits
    QSqlQueryModel* model = tmpevennement.rechercherAvancee(nom, theme, lieu, type, publiccible, sponsors, budgetMin, budgetMax, programme);

    if (model) {
        // Mettre à jour la table avec les résultats de la recherche
        ui->tabevennement->setModel(model);
    } else {
        QMessageBox::critical(this, QObject::tr("Recherche avancée"),
                              QObject::tr("Erreur lors de la recherche."),
                              QMessageBox::Ok);
    }

}

void MainWindow::on_pb_supprimer_4_clicked()
{
    // Récupération du nom de l'événement pour la suppression depuis le QLineEdit nommé lineEdit3
    QString nom = ui->lineEdit3->text();

    // Contrôle de saisie : vérifier que le champ nom n'est pas vide
    if (nom.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer le nom de l'événement à supprimer.");
        return; // Arrêter l'exécution si le nom est vide
    }

    // Suppression de l'événement
    bool test = tmpevennement.supprimer(nom);  // Utilisation de la méthode supprimer de la classe Evennement

    if (test)
    {
        // Mise à jour de la table pour afficher les événements après suppression
        ui->tabevennement->setModel(tmpevennement.afficher());  // Rafraîchissement de la table

        QMessageBox::information(nullptr, QObject::tr("Supprimer un évènement"),
                QObject::tr("Événement supprimé avec succès.\n"
                            "Click Cancel to exit."), QMessageBox::Cancel);
    }
    else
    {
        QMessageBox::critical(nullptr, QObject::tr("Supprimer un évènement"),
                QObject::tr("Erreur lors de la suppression de l'événement.\n"
                            "Click Cancel to exit."), QMessageBox::Cancel);
    }
}

void MainWindow::on_pb_imprimer_clicked()
{
    // Récupérer le contenu à imprimer
    QString eventDetails = ui->textEdit_eventDetails->toPlainText();

    if (eventDetails.isEmpty()) {
        QMessageBox::warning(this, "Aucun événement", "Aucun événement sélectionné ou affiché.");
        return;
    }

    // Créer un objet QPrinter pour l'impression
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog printDialog(&printer, this);
    if (printDialog.exec() == QDialog::Accepted) {
        // Si l'utilisateur accepte l'impression, on utilise QPainter pour imprimer
        QPainter painter(&printer);

        // Commencer l'impression
        if (painter.begin(&printer)) {
            // Imprimer les détails de l'événement
            painter.drawText(100, 100, eventDetails);  // Placer le texte à la position (100,100)
            painter.end();  // Terminer l'impression
        } else {
            QMessageBox::warning(this, "Erreur d'impression", "Impossible de démarrer l'impression.");
        }
    }
}
