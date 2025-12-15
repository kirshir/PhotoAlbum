#include "photomanager.h"
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QUuid>

PhotoManager::PhotoManager(QObject* parent) : QObject(parent) {
    // Инициализация
}

PhotoManager::~PhotoManager() {
    for (Photo* photo : m_photos) {
        delete photo;
    }
    m_photos.clear();

    for (Album* album : m_albums) {
        delete album;
    }
    m_albums.clear();

    for (Tag* tag : m_tags) {
        delete tag;
    }
    m_tags.clear();
}

Photo* PhotoManager::loadPhoto(const QString& filePath, const QString& description) {
    if (!QFile::exists(filePath)) {
        return nullptr;
    }

    Photo* photo = new Photo(filePath, description);
        m_photos.append(photo);
        return photo;
}

bool PhotoManager::deletePhoto(Photo* photo) {
    if (!photo) return false;

    for (Album* album : m_albums) {
        album->removePhoto(photo);
    }

    m_photos.removeAll(photo);
    delete photo;

    return true;
}

Album* PhotoManager::createAlbum(const QString& name) {
    Album* album = new Album(name);
    m_albums.append(album);
    return album;
}


bool PhotoManager::deleteAlbum(Album* album) {
    if (!album) return false;

    m_albums.removeAll(album);
    delete album;

    return true;
}

QVector<Photo*> PhotoManager::searchPhotos(const QVector<Album*>& albums, const QString& query, SearchStrategy* strategy) {
    if (!strategy || query.isEmpty()) {
        return QVector<Photo*>();
    }

    return strategy->search(albums, query);
}

bool PhotoManager::exportAlbum(Album* album, const QString& exportPath) {
    if (!album) return false;

    QJsonObject json = album->toJson();

    QJsonArray photosArray;
    QVector<Photo*> photos = album->getAllPhotos();
    for (Photo* photo : photos) {
        QJsonObject photoJson = photo->toJson();
        photosArray.append(photoJson);
    }
    json["exportedPhotos"] = photosArray;

    QJsonDocument doc(json);
    QFile file(exportPath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        return true;
    }

    return false;
}

Album* PhotoManager::importAlbum(const QString& importPath) {
    QFile file(importPath);
    if (!file.open(QIODevice::ReadOnly)) {
        return nullptr;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject json = doc.object();

    Album* album = Album::fromJson(json);

    if (album) {
        m_albums.append(album);

        QJsonArray photosArray = json["exportedPhotos"].toArray();
        for (const QJsonValue& value : photosArray) {
            QJsonObject photoJson = value.toObject();
            Photo* photo = Photo::fromJson(photoJson);
            if (photo) {
                m_photos.append(photo);
                album->addPhoto(photo);

                QJsonArray tagsArray = photoJson["tags"].toArray();
                for (const QJsonValue& tagValue : tagsArray) {
                    QString tagName = tagValue.toString();
                    Tag* tag = findTag(tagName);
                    if (!tag) {
                        tag = createTag(tagName);
                    }
                    photo->addTag(tag);
                }
            }
        }
    }

    return album;
}

Tag* PhotoManager::createTag(const QString& name) {
    Tag* existingTag = findTag(name);
    if (existingTag) {
        return existingTag;
    }

    Tag* tag = new Tag(name);
    m_tags.append(tag);
    return tag;
}

Tag* PhotoManager::findTag(const QString& name) const {
    for (Tag* tag : m_tags) {
        if (tag->getName() == name) {
            return tag;
        }
    }
    return nullptr;
}

QVector<Tag*> PhotoManager::getAllTags() const {
    return m_tags;
}

