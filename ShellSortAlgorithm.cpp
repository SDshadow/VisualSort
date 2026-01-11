#include "ShellSortAlgorithm.h"
#include <algorithm>

ShellSortAlgorithm::ShellSortAlgorithm()
{
}

void ShellSortAlgorithm::swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    incSwap();
}

void ShellSortAlgorithm::doSort(QVector<int>& array)
{
    int n = array.size();
    if (n <= 1) return;

    incFunctionCall();

    // 希尔增量序列：gap 从 n/2 开始，每次减半
    for (int gap = n / 2; gap > 0; gap /= 2) {
        incLoop();
        updateNestingDepth(1);
        // 对每个子序列进行插入排序
        for (int i = gap; i < n; ++i) {
            incLoop();
            updateNestingDepth(2);
            int temp = array[i];
            int j = i;
            while (j >= gap) {
                incLoop();
                updateNestingDepth(3);
                incComparison();
                if (array[j - gap] > temp) {
                    array[j] = array[j - gap];
                    incSwap(); // 移动元素视为交换
                    j -= gap;
                } else {
                    break;
                }
            }
            array[j] = temp;
        }
    }
}

