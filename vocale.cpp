#include "vocale.h"
#include <QDebug>
#include <QDir>

Vocale::Vocale(QObject *parent) : QObject(parent), process(nullptr) {}

Vocale::~Vocale() {
}
void Vocale::startAudioCapture()
{ if (process) {
        qDebug() << "Un processus est déjà en cours.";
        return;
    }

    qDebug() << "Starting audio capture...";  // Débogage - Démarrage de la capture audio

    process = new QProcess(this);
    QString pythonExecutable = "C:/Users/Client/AppData/Local/Programs/Python/Python312/python.exe";  // Chemin absolu
    qDebug() << "Using Python executable: " << pythonExecutable;

    QString scriptPath = QDir::current().filePath("C:/speech_to_text.py");  // Utiliser le chemin relatif du script Python

    qDebug() << "Script path: " << scriptPath; // Afficher le chemin du script

    connect(process, &QProcess::readyReadStandardOutput, [this]() {
        QString output = process->readAllStandardOutput().trimmed();

        // Filtrer uniquement les lignes de texte reconnues
        QStringList lines = output.split('\n', QString::SkipEmptyParts);
        for (const QString &line : lines) {
            if (line.contains("Recognized text:")) {
                QString recognizedText = line.mid(QString("Recognized text:").length()).trimmed();
                emit textCaptured(recognizedText); // Émettre uniquement le texte reconnu
            }
        }
    });


    connect(process, &QProcess::readyReadStandardError, [this]() {
        QString error = process->readAllStandardError().trimmed();
        qDebug() << "Process error: " << error;  // Affiche les erreurs du processus Python
    });

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), [this](int exitCode, QProcess::ExitStatus exitStatus) {
        qDebug() << "Python process finished with exit code: " << exitCode << " and exit status: " << exitStatus;
    });

    qDebug() << "Starting process...";  // Débogage - Avant de lancer le processus
    process->start(pythonExecutable, QStringList() << scriptPath);
    if (!process->waitForStarted()) {
        qDebug() << "Failed to start the process.";
    }
}

void Vocale::stopAudioCapture()
{
    if (process) {
        process->terminate(); // Envoyer un signal pour terminer le script Python
        process->deleteLater();
        process = nullptr;
        qDebug() << "Process stopped."; // Débogage
    }
}
