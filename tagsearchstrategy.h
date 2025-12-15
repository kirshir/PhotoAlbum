#ifndef TAGSEARCHSTRATEGY_H
#define TAGSEARCHSTRATEGY_H

#include "searchstrategy.h"

class TagSearchStrategy : public SearchStrategy {
public:
    QVector<Photo*> search(const QVector<Album*>& albums, const QString& query) const override;
};

#endif // TAGSEARCHSTRATEGY_H
