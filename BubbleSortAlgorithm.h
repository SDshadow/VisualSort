#pragma once

#include "SortAlgorithmBase.h"

class BubbleSortAlgorithm : public SortAlgorithmBase
{
public:
    BubbleSortAlgorithm();
    QString name() const override { return "冒泡排序"; }

protected:
    void doSort(QVector<int>& array) override;

private:
    // 辅助函数，用于交换元素
    void swap(int& a, int& b);
};

