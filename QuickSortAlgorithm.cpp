#include "QuickSortAlgorithm.h"
#include <algorithm>
#include <stack>
#include <QRandomGenerator>

QuickSortAlgorithm::QuickSortAlgorithm()
{
}

void QuickSortAlgorithm::swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
    incSwap();
}

int QuickSortAlgorithm::partition(QVector<int>& array, int low, int high, int depth)
{
    incFunctionCall();
    updateNestingDepth(depth);

    // 随机选择枢轴，避免最坏情况
    int randomIndex = QRandomGenerator::global()->bounded(low, high + 1);
    // 将枢轴交换到第一个位置
    if (randomIndex != low) {
        swap(array[randomIndex], array[low]);
    }

    int pivot = array[low]; // 现在枢轴在low位置
    int i = low, j = high;
    while (i < j) {
        incLoop();
        // 从右向左找小于pivot的元素
        while (i < j && array[j] >= pivot) {
            incLoop();
            incComparison();
            --j;
        }
        if (i < j) {
            array[i] = array[j];
            incSwap(); // 移动元素视为交换
            ++i;
        }
        // 从左向右找大于pivot的元素
        while (i < j && array[i] <= pivot) {
            incLoop();
            incComparison();
            ++i;
        }
        if (i < j) {
            array[j] = array[i];
            incSwap();
            --j;
        }
    }
    array[i] = pivot;
    return i;
}

void QuickSortAlgorithm::quickSort(QVector<int>& array, int low, int high, int depth)
{
    incFunctionCall();
    updateNestingDepth(depth);
    if (low < high) {
        int pivotPos = partition(array, low, high, depth + 1);
        quickSort(array, low, pivotPos - 1, depth + 1);
        quickSort(array, pivotPos + 1, high, depth + 1);
    }
}

void QuickSortAlgorithm::doSort(QVector<int>& array)
{
    int n = array.size();
    if (n <= 1) return;
    incFunctionCall();
    // 使用递归实现，但为了避免栈溢出，可以改用栈模拟递归（这里使用递归简单）
    quickSort(array, 0, n - 1, 1);
}

