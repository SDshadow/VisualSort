#include "BubbleSortAlgorithm.h"
#include <algorithm>

BubbleSortAlgorithm::BubbleSortAlgorithm()
{
}

void BubbleSortAlgorithm::swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    incSwap();
}

void BubbleSortAlgorithm::doSort(QVector<int>& array)
{
    int n = array.size();
    if (n <= 1) return;

    incFunctionCall(); // 进入 doSort 视为一次函数调用

    for (int i = 0; i < n - 1; ++i) {
        incLoop(); // 外层循环
        updateNestingDepth(1); // 嵌套深度为1（外层）
        for (int j = 0; j < n - 1 - i; ++j) {
            incLoop(); // 内层循环
            updateNestingDepth(2); // 嵌套深度为2（内层）
            incComparison();
            if (array[j] > array[j + 1]) {
                swap(array[j], array[j + 1]);
            }
        }
    }
}

