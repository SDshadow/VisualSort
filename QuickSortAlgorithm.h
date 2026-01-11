#pragma once

#include "SortAlgorithmBase.h"

class QuickSortAlgorithm : public SortAlgorithmBase
{
public:
    QuickSortAlgorithm();
    QString name() const override { return "快速排序"; }

protected:
    void doSort(QVector<int>& array) override;

private:
    void quickSort(QVector<int>& array, int low, int high, int depth);
    int partition(QVector<int>& array, int low, int high, int depth);
    void swap(int& a, int& b);
};

