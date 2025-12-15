#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QObject>
#include <QVector>
#include "user.h"

class PhotoManager;

class UserManager : public QObject {
    Q_OBJECT

public:
    UserManager(QObject* parent = nullptr);
    ~UserManager();

    User* createUser(const QString& username);
    User* findUser(const QString& username) const;
    bool deleteUser(const QString& username);

    QVector<User*> getAllUsers() const;

    bool saveData();
    bool loadData();

    void setCurrentUsername(const QString& username);
    QString getCurrentUsername() const;

    bool saveAppState();
    bool loadAppState(PhotoManager* photoManager = nullptr);

    bool saveUserAlbumsState(User* user, const QVector<Album*>& openAlbums);
    QVector<QString> loadUserAlbumsState(User* user);

private:
    QVector<User*> m_users;
    QString m_dataFilePath;
    QString m_appStateFilePath;
    QString m_currentUsername;

    void initializeDataDirectory();
};

#endif // USERMANAGER_H
