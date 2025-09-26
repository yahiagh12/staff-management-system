#include "emailgenerator.h"
#include <QSslSocket>
#include <QDebug>

EmailGenerator::EmailGenerator()
    : smtpServer("smtp.gmail.com"), smtpPort(465), username(""), password("") {}

EmailGenerator::EmailGenerator(const QString &smtpServer, int smtpPort, const QString &username, const QString &password)
    : smtpServer(smtpServer), smtpPort(smtpPort), username(username), password(password) {}

void EmailGenerator::setRecipient(const QString &recipient) {
    this->recipient = recipient;
}

void EmailGenerator::setSubject(const QString &subject) {
    this->subject = subject;
}

void EmailGenerator::setBody(const QString &body) {
    this->body = body;
}

int EmailGenerator::sendEmail() {
    QSslSocket socket;
    socket.connectToHostEncrypted(smtpServer, smtpPort);

    if (!socket.waitForConnected()) {
        qDebug() << "Erreur de connexion au serveur SMTP:" << socket.errorString();
        return -1;
    }

    // Envoi de la commande HELO
    socket.write("HELO localhost\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de HELO:" << socket.errorString();
        return -1;
    }

    // Authentification
    socket.write("AUTH LOGIN\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'authentification (AUTH LOGIN):" << socket.errorString();
        return -1;
    }

    socket.write(QByteArray(username.toUtf8()).toBase64() + "\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi du nom d'utilisateur:" << socket.errorString();
        return -1;
    }

    socket.write(QByteArray(password.toUtf8()).toBase64() + "\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi du mot de passe:" << socket.errorString();
        return -1;
    }

    // Envoi du mail
    socket.write("MAIL FROM:<" + username.toUtf8() + ">\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi du MAIL FROM:" << socket.errorString();
        return -1;
    }

    socket.write("RCPT TO:<" + recipient.toUtf8() + ">\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi du RCPT TO:" << socket.errorString();
        return -1;
    }

    socket.write("DATA\r\n");
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi de DATA:" << socket.errorString();
        return -1;
    }

    QString data = "From: " + username + "\r\n";
    data += "To: " + recipient + "\r\n";
    data += "Subject: " + subject + "\r\n";
    data += "\r\n";
    data += body + "\r\n";
    data += ".\r\n";

    socket.write(data.toUtf8());
    if (!socket.waitForBytesWritten() || !socket.waitForReadyRead()) {
        qDebug() << "Erreur lors de l'envoi du contenu de l'e-mail:" << socket.errorString();
        return -1;
    }

    socket.write("QUIT\r\n");
    socket.waitForBytesWritten();
    socket.close();

    qDebug() << "E-mail envoyé avec succès.";
    return 0;
}

