#ifndef DESCRIPTIONSEARCHSTRATEGY_H
#define DESCRIPTIONSEARCHSTRATEGY_H

#include "searchstrategy.h"

class DescriptionSearchStrategy : public SearchStrategy {
public:
    QVector<Photo*> search(const QVector<Album*>& albums, const QString& query) const override;
};

#endif // DESCRIPTIONSEARCHSTRATEGY_H
