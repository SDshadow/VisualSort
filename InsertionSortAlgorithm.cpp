#include "InsertionSortAlgorithm.h"
#include <algorithm>

InsertionSortAlgorithm::InsertionSortAlgorithm()
{
}

void InsertionSortAlgorithm::swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    incSwap();
}

void InsertionSortAlgorithm::doSort(QVector<int>& array)
{
    int n = array.size();
    if (n <= 1) return;

    incFunctionCall();

    for (int i = 1; i < n; ++i) {
        incLoop();
        updateNestingDepth(1);
        int key = array[i];
        int j = i - 1;
        while (j >= 0) {
            incLoop();
            updateNestingDepth(2);
            incComparison();
            if (array[j] > key) {
                array[j + 1] = array[j];
                incSwap(); // 移动元素视为交换
                --j;
            } else {
                break;
            }
        }
        array[j + 1] = key;
    }
}

