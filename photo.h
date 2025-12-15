#ifndef PHOTO_H
#define PHOTO_H

#include <QString>
#include <QDateTime>
#include <QVector>
#include <QPixmap>
#include "tag.h"

class Photo {
public:
    Photo(const QString& filePath, const QString& description = "");
    ~Photo();

    QString getFilePath() const;
    QString getFileName() const;
    QString getDisplayFileName() const;
    QString getDescription() const;
    void setDescription(const QString& description);

    QDateTime getDateAdded() const;
    void setDateAdded(const QDateTime& date);

    QVector<Tag*>& getTags();
    void addTag(Tag* tag);
    void removeTag(Tag* tag);
    bool hasTag(Tag* tag) const;
    void clearTags();

    QPixmap getThumbnail(int maxSize = 150) const;
    QPixmap getFullImage() const;

    // JSON сериализация
    QJsonObject toJson() const;
    static Photo* fromJson(const QJsonObject& json);

private:
    QString m_filePath;
    QString m_description;
    QDateTime m_dateAdded;
    QVector<Tag*> m_tags;
};

Q_DECLARE_METATYPE(Photo*)

#endif // PHOTO_H
