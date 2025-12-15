#include "tagsearchstrategy.h"

QVector<Photo*> TagSearchStrategy::search(const QVector<Album*>& albums, const QString& query) const {
    QVector<Photo*> results;

    for (Album* album : albums) {
        QVector<Photo*> photos = album->getAllPhotos();
        for (Photo* photo : photos) {
            const QVector<Tag*>& tags = photo->getTags();
            for (Tag* tag : tags) {
                if (tag->getName().contains(query, Qt::CaseInsensitive)) {
                    if (!results.contains(photo)) {
                        results.append(photo);
                    }
                    break;
                }
            }
        }
    }

    return results;
}
