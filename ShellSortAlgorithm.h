#pragma once

#include "SortAlgorithmBase.h"

class ShellSortAlgorithm : public SortAlgorithmBase
{
public:
    ShellSortAlgorithm();
    QString name() const override { return "希尔排序"; }

protected:
    void doSort(QVector<int>& array) override;

private:
    void swap(int& a, int& b);
};

