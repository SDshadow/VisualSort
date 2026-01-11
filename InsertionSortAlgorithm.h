#pragma once

#include "SortAlgorithmBase.h"

class InsertionSortAlgorithm : public SortAlgorithmBase
{
public:
    InsertionSortAlgorithm();
    QString name() const override { return "插入排序"; }

protected:
    void doSort(QVector<int>& array) override;

private:
    void swap(int& a, int& b);
};

