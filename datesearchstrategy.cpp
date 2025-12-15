#include "datesearchstrategy.h"

QVector<Photo*> DateSearchStrategy::search(const QVector<Album*>& albums, const QString& query) const {
    QVector<Photo*> results;

    QDate searchDate = QDate::fromString(query.trimmed(), "yyyy-MM-dd");
    if (!searchDate.isValid()) {
        searchDate = QDate::fromString(query.trimmed(), "dd.MM.yyyy");
    }
    if (!searchDate.isValid()) {
        for (Album* album : albums) {
            QVector<Photo*> photos = album->getAllPhotos();
            for (Photo* photo : photos) {
                QString dateString = photo->getDateAdded().toString("yyyy-MM-dd");
                if (dateString.contains(query, Qt::CaseInsensitive)) {
                    results.append(photo);
                }
            }
        }
        return results;
    }

    for (Album* album : albums) {
        QVector<Photo*> photos = album->getAllPhotos();
        for (Photo* photo : photos) {
            if (photo->getDateAdded().date() == searchDate) {
                results.append(photo);
            }
        }
    }

    return results;
}
