#include "photo.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QFileInfo>
#include <QImageReader>

Photo::Photo(const QString& filePath, const QString& description)
    : m_filePath(filePath), m_description(description), m_dateAdded(QDateTime::currentDateTime()) {}

Photo::~Photo() {
    m_tags.clear();
}

QString Photo::getFilePath() const {
    return m_filePath;
}

QString Photo::getFileName() const {
    return QFileInfo(m_filePath).fileName();
}

QString Photo::getDisplayFileName() const {
    QString fileName = QFileInfo(m_filePath).fileName();
    int underscorePos = fileName.lastIndexOf('_');
    if (underscorePos > 0) {
        QString suffix = fileName.mid(underscorePos + 1);
        bool isNumeric = true;
        for (QChar c : suffix) {
            if (!c.isDigit()) {
                isNumeric = false;
                break;
            }
        }
        if (isNumeric && !suffix.isEmpty()) {
            fileName = fileName.left(underscorePos);
            QString extension = QFileInfo(fileName).suffix();
            if (!extension.isEmpty()) {
                fileName += "." + extension;
            }
        }
    }
    return fileName;
}


QString Photo::getDescription() const {
    return m_description;
}

void Photo::setDescription(const QString& description) {
    m_description = description;
}

QDateTime Photo::getDateAdded() const {
    return m_dateAdded;
}

void Photo::setDateAdded(const QDateTime& date) {
    m_dateAdded = date;
}

QVector<Tag*>& Photo::getTags() {
    return m_tags;
}

void Photo::addTag(Tag* tag) {
    if (!m_tags.contains(tag)) {
        m_tags.append(tag);
    }
}

void Photo::removeTag(Tag* tag) {
    m_tags.removeAll(tag);
}

bool Photo::hasTag(Tag* tag) const {
    return m_tags.contains(tag);
}

void Photo::clearTags() {
    m_tags.clear();
}

QPixmap Photo::getThumbnail(int maxSize) const {
    QImageReader reader(m_filePath);
    reader.setScaledSize(QSize(maxSize, maxSize));
    reader.setScaledSize(reader.size().scaled(maxSize, maxSize, Qt::KeepAspectRatio));
    return QPixmap::fromImage(reader.read());
}

QPixmap Photo::getFullImage() const {
    return QPixmap(m_filePath);
}

QJsonObject Photo::toJson() const {
    QJsonObject json;
    json["filePath"] = m_filePath;
    json["description"] = m_description;
    json["dateAdded"] = m_dateAdded.toString(Qt::ISODate);

    QJsonArray tagsArray;
    for (Tag* tag : m_tags) {
        tagsArray.append(tag->getName());
    }
    json["tags"] = tagsArray;

    return json;
}

Photo* Photo::fromJson(const QJsonObject& json) {
    QString filePath = json["filePath"].toString();
    QString description = json["description"].toString();
    QString dateString = json["dateAdded"].toString();

    Photo* photo = new Photo(filePath, description);
    if (!dateString.isEmpty()) {
        photo->setDateAdded(QDateTime::fromString(dateString, Qt::ISODate));
    }

    return photo;
}
