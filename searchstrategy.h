#ifndef SEARCHSTRATEGY_H
#define SEARCHSTRATEGY_H

#include <QVector>
#include "photo.h"
#include "album.h"

class SearchStrategy {
public:
    virtual ~SearchStrategy() = default;
    virtual QVector<Photo*> search(const QVector<Album*>& albums, const QString& query) const = 0;
};

#endif // SEARCHSTRATEGY_H
