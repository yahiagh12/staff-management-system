#ifndef EMAILGENERATOR_H
#define EMAILGENERATOR_H

#include <QString>

class EmailGenerator
{
public:
    EmailGenerator();
    EmailGenerator(const QString &smtpServer, int smtpPort, const QString &username, const QString &password);

    void setRecipient(const QString &recipient);
    void setSubject(const QString &subject);
    void setBody(const QString &body);

    int sendEmail();

private:
    QString smtpServer;
    int smtpPort;
    QString username;
    QString password;

    QString recipient;
    QString subject;
    QString body;
};

#endif // EMAILGENERATOR_H

