#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>
#include "connexion.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Connexion c;
    MainWindow w;

    // Attempt to open the database connection
    if (c.ouvrirConnexion()) {
        w.show(); // Show the main window
        QMessageBox::information(nullptr, QObject::tr("Database Connection Successful"),
                                 QObject::tr("The database connection was established successfully.\n"
                                             "Click OK to continue."),
                                 QMessageBox::Ok);
    } else {
        QMessageBox::critical(nullptr, QObject::tr("Database Connection Failed"),
                              QObject::tr("Unable to establish a connection to the database.\n"
                                          "The application will now exit."),
                              QMessageBox::Ok);
        return -1; // Exit the application if the connection fails
    }

    // Apply a modern global stylesheet
    a.setStyleSheet(
        "QMainWindow { "
        "   background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:1, "
        "              stop:0 #4A90E2, stop:1 #50E3C2); "
        "   border: none; "
        "} "
        "QTabWidget::pane { "
        "   border: 1px solid #ccc; "
        "   background: rgba(255, 255, 255, 0.8); "
        "   border-radius: 10px; "
        "} "
        "QTabBar::tab { "
        "   background: rgba(255, 255, 255, 0.7); "
        "   padding: 10px; "
        "   border: 1px solid #ddd; "
        "   border-radius: 10px; "
        "   margin: 2px; "
        "} "
        "QTabBar::tab:selected { "
        "   background: rgba(255, 255, 255, 1.0); "
        "   font-weight: bold; "
        "   color: #333; "
        "   border: 2px solid #50E3C2; "
        "} "
        "QPushButton { "
        "   background-color: #50E3C2; "
        "   color: white; "
        "   border-radius: 8px; "
        "   padding: 8px 16px; "
        "   border: none; "
        "   font-size: 14px; "
        "   font-weight: bold; "
        "} "
        "QPushButton:hover { "
        "   background-color: #4A90E2; "
        "} "
        "QLineEdit, QSpinBox { "
        "   border: 2px solid #ccc; "
        "   border-radius: 8px; "
        "   padding: 6px; "
        "   background: rgba(255, 255, 255, 0.9); "
        "   font-size: 14px; "
        "} "
        "QLabel { "
        "   font-size: 10px; "
        "   font-weight: bold; "
        "   color: #000000; "
        "} "
        "QTableView { "
        "   border: 1px solid #ddd; "
        "   gridline-color: #ddd; "
        "   background: rgba(255, 255, 255, 0.95); "
        "   background: rgba(255, 255, 255, 0.95); "
        "   background: rgba(255, 255, 255, 0.95); "
        "   alternate-background-color: #f7f7f7; "
        "   border-radius: 8px; "
        "} "
        "QScrollBar:vertical { "
        "   background: rgba(0, 0, 0, 0.1); "
        "   width: 12px; "
        "   border-radius: 6px; "
        "} "
        "QScrollBar::handle:vertical { "
        "   background: #50E3C2; "
        "   border-radius: 6px; "
        "}  "
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { "
        "   height: 0px; "
        "   width: 0px; "
        "} "
    );

    return a.exec();
}
