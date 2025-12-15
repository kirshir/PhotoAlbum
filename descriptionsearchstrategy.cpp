#include "descriptionsearchstrategy.h"

QVector<Photo*> DescriptionSearchStrategy::search(const QVector<Album*>& albums, const QString& query) const {
    QVector<Photo*> results;

    for (Album* album : albums) {
        QVector<Photo*> photos = album->getAllPhotos();
        for (Photo* photo : photos) {
            if (photo->getDescription().contains(query, Qt::CaseInsensitive)) {
                results.append(photo);
            }
        }
    }

    return results;
}
