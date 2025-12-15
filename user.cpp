#include "user.h"
#include <QJsonObject>
#include <QJsonArray>

User::User(const QString& username) : m_username(username) {}

User::~User() {
    m_albums.clear();
}

QString User::getUsername() const {
    return m_username;
}

void User::setUsername(const QString& username) {
    m_username = username;
}

QVector<Album*>& User::getAlbums() {
    return m_albums;
}

void User::addAlbum(Album* album) {
    if (!m_albums.contains(album)) {
        m_albums.append(album);
    }
}

void User::removeAlbum(Album* album) {
    m_albums.removeAll(album);
}

bool User::hasAlbum(Album* album) const {
    return m_albums.contains(album);
}

QJsonObject User::toJson() const {
    QJsonObject json;
    json["username"] = m_username;

    QJsonArray albumsArray;
    for (Album* album : m_albums) {
        albumsArray.append(album->getName());
    }
    json["albums"] = albumsArray;

    return json;
}

User* User::fromJson(const QJsonObject& json) {
    QString username = json["username"].toString();
    User* user = new User(username);
    return user;
}
