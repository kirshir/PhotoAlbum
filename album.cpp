#include "album.h"
#include <QJsonObject>
#include <QJsonArray>

Album::Album(const QString& name) : m_name(name), m_dateCreated(QDateTime::currentDateTime()) {}

Album::~Album() {
    m_photos.clear();
    m_tags.clear();
}

QString Album::getName() const {
    return m_name;
}

void Album::setName(const QString& name) {
    m_name = name;
}

QDateTime Album::getDateCreated() const {
    return m_dateCreated;
}

QVector<Photo*>& Album::getPhotos() {
    return m_photos;
}

void Album::addPhoto(Photo* photo) {
    if (!m_photos.contains(photo)) {
        m_photos.append(photo);
        for (Tag* tag : m_tags) {
            if (!photo->hasTag(tag)) {
                photo->addTag(tag);
            }
        }
    }
}

void Album::removePhoto(Photo* photo) {
    m_photos.removeAll(photo);
}

bool Album::hasPhoto(Photo* photo) const {
    return m_photos.contains(photo);
}

QVector<Tag*>& Album::getTags() {
    return m_tags;
}

void Album::addTag(Tag* tag) {
    if (!m_tags.contains(tag)) {
        m_tags.append(tag);
    }
}

void Album::removeTag(Tag* tag) {
    m_tags.removeAll(tag);
}

bool Album::hasTag(Tag* tag) const {
    return m_tags.contains(tag);
}

int Album::getPhotoCount() const {
    return m_photos.size();
}

QVector<Photo*> Album::getAllPhotos() const {
    return m_photos;
}

QJsonObject Album::toJson() const {
    QJsonObject json;
    json["name"] = m_name;
    json["dateCreated"] = m_dateCreated.toString(Qt::ISODate);
    json["type"] = "album";

    QJsonArray photosArray;
    for (Photo* photo : m_photos) {
        photosArray.append(photo->getFilePath());
    }
    json["photos"] = photosArray;

    QJsonArray tagsArray;
    for (Tag* tag : m_tags) {
        tagsArray.append(tag->getName());
    }
    json["tags"] = tagsArray;

    return json;
}

Album* Album::fromJson(const QJsonObject& json) {
    QString name = json["name"].toString();
    Album* album = new Album(name);

    QString dateString = json["dateCreated"].toString();
    if (!dateString.isEmpty()) {
        // Для существующего альбома не меняем дату создания
    }

    return album;
}
