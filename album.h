#ifndef ALBUM_H
#define ALBUM_H

#include <QString>
#include <QVector>
#include <QDateTime>
#include "photo.h"
#include "tag.h"

class Album {
public:
    Album(const QString& name);
    virtual ~Album();

    QString getName() const;
    void setName(const QString& name);

    QDateTime getDateCreated() const;

    QVector<Photo*>& getPhotos();
    void addPhoto(Photo* photo);
    void removePhoto(Photo* photo);
    bool hasPhoto(Photo* photo) const;

    QVector<Tag*>& getTags();
    void addTag(Tag* tag);
    void removeTag(Tag* tag);
    bool hasTag(Tag* tag) const;

    virtual int getPhotoCount() const;
    virtual QVector<Photo*> getAllPhotos() const;

    virtual QJsonObject toJson() const;
    static Album* fromJson(const QJsonObject& json);

protected:
    QString m_name;
    QDateTime m_dateCreated;
    QVector<Photo*> m_photos;
    QVector<Tag*> m_tags;
};

Q_DECLARE_METATYPE(Album*)

#endif // ALBUM_H
