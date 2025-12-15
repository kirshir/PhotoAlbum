#ifndef DATESEARCHSTRATEGY_H
#define DATESEARCHSTRATEGY_H

#include "searchstrategy.h"

class DateSearchStrategy : public SearchStrategy {
public:
    QVector<Photo*> search(const QVector<Album*>& albums, const QString& query) const override;
};

#endif // DATESEARCHSTRATEGY_H
