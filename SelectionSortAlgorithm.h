#pragma once

#include "SortAlgorithmBase.h"

class SelectionSortAlgorithm : public SortAlgorithmBase
{
public:
    SelectionSortAlgorithm();
    QString name() const override { return "选择排序"; }

protected:
    void doSort(QVector<int>& array) override;

private:
    void swap(int& a, int& b);
};

