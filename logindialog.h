#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QGroupBox>
#include "usermanager.h"

class LoginDialog : public QDialog {
    Q_OBJECT

public:
    LoginDialog(UserManager* userManager, QWidget* parent = nullptr);
    ~LoginDialog();

    User* getSelectedUser() const;

private slots:
    void onLoginClicked();
    void onCreateUserClicked();
    void onUserSelectionChanged();

private:
    UserManager* m_userManager;
    User* m_selectedUser;

    QComboBox* m_userComboBox;
    QLineEdit* m_newUserEdit;
    QPushButton* m_loginButton;
    QPushButton* m_createButton;
    QPushButton* m_cancelButton;

    void setupUI();
    void populateUserList();
};

#endif // LOGINDIALOG_H
