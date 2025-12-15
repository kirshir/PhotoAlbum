#ifndef USER_H
#define USER_H

#include <QString>
#include <QVector>
#include "album.h"

class User {
public:
    User(const QString& username);
    ~User();

    QString getUsername() const;
    void setUsername(const QString& username);

    QVector<Album*>& getAlbums();
    void addAlbum(Album* album);
    void removeAlbum(Album* album);
    bool hasAlbum(Album* album) const;

    QJsonObject toJson() const;
    static User* fromJson(const QJsonObject& json);

private:
    QString m_username;
    QVector<Album*> m_albums;
};

#endif // USER_H
