#include "usermanager.h"
#include "photomanager.h"
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>

UserManager::UserManager(QObject* parent) : QObject(parent) {
    initializeDataDirectory();
}

UserManager::~UserManager() {
    for (User* user : m_users) {
        delete user;
    }
    m_users.clear();
}

User* UserManager::createUser(const QString& username) {
    User* existingUser = findUser(username);
    if (existingUser) {
        return existingUser;
    }

    User* user = new User(username);
    m_users.append(user);
    saveData();
    return user;
}

User* UserManager::findUser(const QString& username) const {
    for (User* user : m_users) {
        if (user->getUsername() == username) {
            return user;
        }
    }
    return nullptr;
}

bool UserManager::deleteUser(const QString& username) {
    User* user = findUser(username);
    if (!user) return false;

    m_users.removeAll(user);
    delete user;
    saveData();
    return true;
}

QVector<User*> UserManager::getAllUsers() const {
    return m_users;
}

bool UserManager::saveData() {
    QJsonObject json;

    QJsonArray usersArray;
    for (User* user : m_users) {
        usersArray.append(user->toJson());
    }
    json["users"] = usersArray;

    QJsonDocument doc(json);
    QFile file(m_dataFilePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        return true;
    }

    return false;
}

bool UserManager::loadData() {
    QFile file(m_dataFilePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject json = doc.object();

    QJsonArray usersArray = json["users"].toArray();
    for (const QJsonValue& value : usersArray) {
        QJsonObject userJson = value.toObject();
        User* user = User::fromJson(userJson);
        if (user) {
            m_users.append(user);
        }
    }

    return true;
}

bool UserManager::saveUserAlbumsState(User* user, const QVector<Album*>& openAlbums) {
    if (!user) return false;

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString stateFilePath = dataPath + "/user_" + user->getUsername() + "_albums.json";

    QJsonObject json;
    QJsonArray albumsArray;

    for (Album* album : openAlbums) {
        QJsonObject albumJson;
        albumJson["name"] = album->getName();
        albumsArray.append(albumJson);
    }

    json["openAlbums"] = albumsArray;

    QJsonDocument doc(json);
    QFile file(stateFilePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        return true;
    }

    return false;
}

QVector<QString> UserManager::loadUserAlbumsState(User* user) {
    QVector<QString> openAlbumNames;

    if (!user) return openAlbumNames;

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString stateFilePath = dataPath + "/user_" + user->getUsername() + "_albums.json";

    QFile file(stateFilePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return openAlbumNames;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject json = doc.object();

    QJsonArray albumsArray = json["openAlbums"].toArray();
    for (const QJsonValue& value : albumsArray) {
        QJsonObject albumJson = value.toObject();
        QString albumName = albumJson["name"].toString();
        openAlbumNames.append(albumName);
    }

    return openAlbumNames;
}

bool UserManager::saveAppState() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString stateFilePath = dataPath + "/app_state.json";

    QJsonObject json;
    json["currentUsername"] = m_currentUsername;

    QJsonArray usersArray;
    for (User* user : m_users) {
        QJsonObject userJson;
        userJson["username"] = user->getUsername();

        QJsonArray albumsArray;
        for (Album* album : user->getAlbums()) {
            QJsonObject albumJson;
            albumJson["name"] = album->getName();

            QJsonArray photosArray;
            for (Photo* photo : album->getAllPhotos()) {
                photosArray.append(photo->toJson());
            }
            albumJson["photos"] = photosArray;
            albumsArray.append(albumJson);
        }
        userJson["albums"] = albumsArray;
        usersArray.append(userJson);
    }
    json["users"] = usersArray;

    QJsonDocument doc(json);
    QFile file(stateFilePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        return true;
    }

    return false;
}

bool UserManager::loadAppState(PhotoManager* photoManager) {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString stateFilePath = dataPath + "/app_state.json";

    QFile file(stateFilePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject json = doc.object();

    m_currentUsername = json["currentUsername"].toString();

    QJsonArray usersArray = json["users"].toArray();
    for (const QJsonValue& userValue : usersArray) {
        QJsonObject userJson = userValue.toObject();
        QString username = userJson["username"].toString();

        User* user = new User(username);

        QJsonArray albumsArray = userJson["albums"].toArray();
        for (const QJsonValue& albumValue : albumsArray) {
            QJsonObject albumJson = albumValue.toObject();
            QString albumName = albumJson["name"].toString();

            Album* album = new Album(albumName);

            QJsonArray photosArray = albumJson["photos"].toArray();
            for (const QJsonValue& photoValue : photosArray) {
                QJsonObject photoJson = photoValue.toObject();
                Photo* photo = Photo::fromJson(photoJson);
                if (photo) {
                    album->addPhoto(photo);

                    if (photoManager) {
                        QJsonArray tagsArray = photoJson["tags"].toArray();
                        for (const QJsonValue& tagValue : tagsArray) {
                            QString tagName = tagValue.toString();
                            Tag* tag = photoManager->findTag(tagName);
                            if (!tag) {
                                tag = photoManager->createTag(tagName);
                            }
                            photo->addTag(tag);
                        }
                    }
                }
            }

            user->addAlbum(album);
        }

        m_users.append(user);
    }

    return true;
}

void UserManager::setCurrentUsername(const QString& username) {
    m_currentUsername = username;
}

QString UserManager::getCurrentUsername() const {
    return m_currentUsername;
}

void UserManager::initializeDataDirectory() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dataDir(dataPath);
    if (!dataDir.exists()) {
        dataDir.mkpath(".");
    }

    m_dataFilePath = dataPath + "/users.json";
    m_appStateFilePath = dataPath + "/app_state.json";
}
