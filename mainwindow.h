#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "security.h"
#include "staff.h"
#include <QMainWindow>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTableView>
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrlQuery>
#include "filtre.h"
#include "historique.h"
#include "sponso.h"
#include "participant.h"
#include "evennement.h"
#include "connexion.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pb_ajouter_clicked();
    void on_pb_supprimer_clicked();
    void on_pb_modifier_clicked();
    void on_pb_confirmer_clicked();
    void on_pb_filter_clicked();
    void on_showAllButton_clicked();
    void generatePdf();
    void captureEcran();
    void on_captureButton_clicked();
    void on_pb_sorter_clicked();


    void on_pb_ajouter2_clicked();
    void on_pb_modifier2_clicked();
    void on_pb_envoyerEmail2_clicked();
    void on_pb_generer2_clicked();
    void on_pb_supprimer2_clicked();
    void on_pb_afficherhistorique2_clicked();
    void on_appliquerFiltre2_clicked();

    void on_modifierbutton_clicked();

    void on_pushButton_imprimer_clicked();

    void on_pushButton_2_clicked();

    void on_search_button_clicked();

    void on_pushButton_4_clicked();

    void on_modifierbutton1_clicked();

    void on_pushButton_clicked();

    void on_modifierbutton_2_clicked();

    void on_pb_ajouter_2_clicked();

    void on_trinom_clicked();

    void on_pb_supprimer1_clicked();

    void sortTable(const QString &queryStr, int columnIndex, bool ascending);


    void on_triprenom_clicked();

    void on_tricin_clicked();

    void on_pushButton_cap_clicked();

    void on_pb_print_clicked();

    void on_pb_pdf_clicked();

    void on_pushButton_id_clicked();

    void on_pushButton_nom_clicked();

    void on_pb_ajouter_4_clicked();

    void on_pb_modifier_2_clicked();

    void on_pb_button_clicked();

    void on_pb_rechercher_clicked();

    void on_pb_supprimer_4_clicked();

    void on_pb_imprimer_clicked();

private:  // Regular member variables
    Ui::MainWindow *ui;
    staff tmpstaff;
    QComboBox *filterComboBox;
    QLineEdit *filterLineEdit;
    QPushButton *filterButton;
    Security tmpSecurity;
    Historique tmpHistorique;
    sponso tmpsponso;
    Participant tmpparticipant;
    evennement tmpevennement;


    void generatePDF(const QString &filename, const QString &destinataire, const QString &objet, const QString &corps);
    void generateWord(const QString &filename, const QString &destinataire, const QString &objet, const QString &corps);
    Filtre filtre;

};

#endif // MAINWINDOW_H
