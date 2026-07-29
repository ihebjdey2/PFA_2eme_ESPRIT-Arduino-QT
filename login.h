#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>

namespace Ui {
class loginferes;
}

class loginferes : public QDialog
{
    Q_OBJECT

public:
    explicit loginferes(QWidget *parent = nullptr);
    ~loginferes();

private slots:
    void on_pushButtonferes_clicked();  // Login
    void on_btn_forgot_passwordferes_clicked();  // Forgot password

private:
    Ui::loginferes *uiferes;

    QString generateTemporaryPasswordferes();
    bool emailExistsInDatabaseferes(const QString &email);
    bool updatePasswordInDatabaseferes(const QString &email, const QString &newPassword);
    void sendResetEmailferes(const QString &email, const QString &password);
    bool sendAutomaticMailferes(const QString &recipient, const QString &subject, const QString &body);
};

#endif // LOGIN_H
