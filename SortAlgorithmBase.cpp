#include "SortAlgorithmBase.h"
#include <QDebug>

SortAlgorithmBase::SortAlgorithmBase()
{
    // 初始化指标
    resetMetrics();
}

void SortAlgorithmBase::sort(QVector<int>& array)
{
    resetMetrics();

    // 记录初始内存使用量（仅数组）
    m_metrics.memoryUsage = array.size() * sizeof(int);

    // 复制原始数组用于稳定性检测（如果数组大小合理）
    QVector<int> original;
    if (array.size() <= 100000) { // 避免巨大数组占用过多内存
        original = array;
    }

    // 开始计时
    m_timer.start();

    // 执行排序核心逻辑（由子类实现）
    doSort(array);

    // 结束计时
    m_metrics.runTimeNs = m_timer.nsecsElapsed();

    // 检测稳定性（仅当保留了原始数组时）
    if (!original.isEmpty()) {
        // 对于每个值，检查原始顺序是否保持
        m_metrics.stable = true;
        QHash<int, int> lastPos;
        for (int i = 0; i < original.size(); ++i) {
            int val = original[i];
            if (lastPos.contains(val)) {
                // 在原始数组中，相同值的元素顺序应该保持
                // 只要排序后相同值的元素顺序不变即可
                m_metrics.stable = false;
                break;
            }
            lastPos[val] = i;
        }
    } else {
        m_metrics.stable = false; // 无法检测时假定不稳定
    }

}

