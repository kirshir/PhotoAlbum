#ifndef PHOTOMANAGER_H
#define PHOTOMANAGER_H

#include <QObject>
#include <QVector>
#include "photo.h"
#include "album.h"
#include "searchstrategy.h"

class PhotoManager : public QObject {
    Q_OBJECT

public:
    PhotoManager(QObject* parent = nullptr);
    ~PhotoManager();

    Photo* loadPhoto(const QString& filePath, const QString& description = "");
    bool deletePhoto(Photo* photo);

    Album* createAlbum(const QString& name);
    bool deleteAlbum(Album* album);

    QVector<Photo*> searchPhotos(const QVector<Album*>& albums, const QString& query, SearchStrategy* strategy);

    bool exportAlbum(Album* album, const QString& exportPath);
    Album* importAlbum(const QString& importPath);

    Tag* createTag(const QString& name);
    Tag* findTag(const QString& name) const;
    QVector<Tag*> getAllTags() const;

private:
    QVector<Photo*> m_photos;
    QVector<Album*> m_albums;
    QVector<Tag*> m_tags;
};

#endif // PHOTOMANAGER_H
