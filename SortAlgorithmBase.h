#pragma once

#include <QVector>
#include <QString>
#include <QElapsedTimer>
#include <memory>

struct SortMetrics
{
    qint64 runTimeNs = 0;           // 运行时间（纳秒）
    quint64 comparisonCount = 0;    // 比较次数
    quint64 swapCount = 0;          // 交换次数
    quint64 memoryUsage = 0;        // 内存使用量（字节）
    bool stable = false;            // 稳定性
    quint64 functionCallCount = 0;  // 函数调用次数
    quint64 loopCount = 0;          // 循环次数
    int maxNestingDepth = 0;        // 最大嵌套深度

    void reset() {
        runTimeNs = 0;
        comparisonCount = 0;
        swapCount = 0;
        memoryUsage = 0;
        stable = false;
        functionCallCount = 0;
        loopCount = 0;
        maxNestingDepth = 0;
    }
};

// 抽象排序算法基类
class SortAlgorithmBase
{
public:
    SortAlgorithmBase();
    virtual ~SortAlgorithmBase() = default;

    void sort(QVector<int>& array);

    // 获取本次排序的性能指标
    const SortMetrics& metrics() const { return m_metrics; }

    virtual QString name() const = 0;

protected:
    // 子类需要实现的纯虚函数：执行排序的核心逻辑
    virtual void doSort(QVector<int>& array) = 0;

    // 指标收集辅助函数（子类可以调用）
    void incComparison(int count = 1) { m_metrics.comparisonCount += count; }
    void incSwap(int count = 1) { m_metrics.swapCount += count; }
    void incFunctionCall(int count = 1) { m_metrics.functionCallCount += count; }
    void incLoop(int count = 1) { m_metrics.loopCount += count; }
    void updateNestingDepth(int depth) {
        if (depth > m_metrics.maxNestingDepth)
            m_metrics.maxNestingDepth = depth;
    }

    // 重置指标（每次排序前调用）
    void resetMetrics() { m_metrics.reset(); }

private:
    SortMetrics m_metrics;
    QElapsedTimer m_timer;
};

