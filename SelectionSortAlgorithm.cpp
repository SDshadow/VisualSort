#include "SelectionSortAlgorithm.h"
#include <algorithm>

SelectionSortAlgorithm::SelectionSortAlgorithm()
{
}

void SelectionSortAlgorithm::swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    incSwap();
}

void SelectionSortAlgorithm::doSort(QVector<int>& array)
{
    int n = array.size();
    if (n <= 1) return;

    incFunctionCall();

    for (int i = 0; i < n - 1; ++i) {
        incLoop();
        updateNestingDepth(1);
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            incLoop();
            updateNestingDepth(2);
            incComparison();
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(array[i], array[minIndex]);
        }
    }
}

