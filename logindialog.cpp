#include "logindialog.h"
#include <QMessageBox>

LoginDialog::LoginDialog(UserManager* userManager, QWidget* parent)
    : QDialog(parent), m_userManager(userManager), m_selectedUser(nullptr) {
    setupUI();
    populateUserList();
}

LoginDialog::~LoginDialog() {}

User* LoginDialog::getSelectedUser() const {
    return m_selectedUser;
}

void LoginDialog::onLoginClicked() {
    QString username = m_userComboBox->currentText().trimmed();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите пользователя или введите имя нового пользователя.");
        return;
    }

    m_selectedUser = m_userManager->findUser(username);
    if (!m_selectedUser) {
        m_selectedUser = m_userManager->createUser(username);
    }

    accept();
}

void LoginDialog::onCreateUserClicked() {
    QString username = m_newUserEdit->text().trimmed();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя пользователя.");
        return;
    }

    if (m_userManager->findUser(username)) {
        QMessageBox::warning(this, "Ошибка", "Пользователь с таким именем уже существует.");
        return;
    }

    m_selectedUser = m_userManager->createUser(username);
    populateUserList();
    m_userComboBox->setCurrentText(username);
}

void LoginDialog::onUserSelectionChanged() {
    QString selectedUser = m_userComboBox->currentText();
    m_newUserEdit->setText(selectedUser);
}

void LoginDialog::setupUI() {
    setWindowTitle("Вход в систему");
    setModal(true);
    setFixedSize(500, 300);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QGroupBox* existingGroup = new QGroupBox("Выбрать пользователя");
    QVBoxLayout* existingLayout = new QVBoxLayout(existingGroup);

    m_userComboBox = new QComboBox();
    m_userComboBox->setMinimumHeight(30);
    existingLayout->addWidget(new QLabel("Существующие пользователи:"));
    existingLayout->addWidget(m_userComboBox);

    mainLayout->addWidget(existingGroup);

    QGroupBox* newGroup = new QGroupBox("Создать нового пользователя");
    QVBoxLayout* newLayout = new QVBoxLayout(newGroup);

    m_newUserEdit = new QLineEdit();
    newLayout->addWidget(new QLabel("Имя пользователя:"));
    newLayout->addWidget(m_newUserEdit);

    mainLayout->addWidget(newGroup);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    m_createButton = new QPushButton("Создать");
    connect(m_createButton, &QPushButton::clicked, this, &LoginDialog::onCreateUserClicked);
    buttonLayout->addWidget(m_createButton);

    buttonLayout->addStretch();

    m_loginButton = new QPushButton("Войти");
    m_loginButton->setDefault(true);
    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    buttonLayout->addWidget(m_loginButton);

    m_cancelButton = new QPushButton("Отмена");
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    buttonLayout->addWidget(m_cancelButton);

    mainLayout->addLayout(buttonLayout);

    connect(m_userComboBox, QOverload<const QString&>::of(&QComboBox::currentTextChanged),
            this, &LoginDialog::onUserSelectionChanged);
}

void LoginDialog::populateUserList() {
    m_userComboBox->clear();
    QVector<User*> users = m_userManager->getAllUsers();
    for (User* user : users) {
        m_userComboBox->addItem(user->getUsername());
    }
}
