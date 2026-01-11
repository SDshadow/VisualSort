#pragma once

#include <QObject>
#include <QVector>
#include <QElapsedTimer>
#include <QStringList>
#include <QFuture>
#include <QFutureWatcher>
#include "SortAlgorithmBase.h"
#include "BubbleSortAlgorithm.h"
#include "SelectionSortAlgorithm.h"
#include "InsertionSortAlgorithm.h"
#include "QuickSortAlgorithm.h"
#include "ShellSortAlgorithm.h"

// 单个算法的测试结果
struct AlgorithmResult
{
    QString algorithmName;
    SortMetrics metrics;
    int dataSize;
    bool success;
};

// 分析器类，负责性能测试
class SortAnalyzer : public QObject
{
    Q_OBJECT

public:
    explicit SortAnalyzer(QObject *parent = nullptr);
    ~SortAnalyzer();

    // 设置测试数据大小
    void setDataSize(int size) { m_dataSize = size; }
    // 设置要测试的算法索引列表（对应 SortFactory 的索引）
    void setAlgorithmIndices(const QVector<int>& indices);

    // 获取可用算法名称列表（用于 UI 填充）
    QStringList availableAlgorithmNames() const;

    // 开始性能测试（异步，在后台线程运行）
    void startAnalysis();
    // 停止测试
    void stopAnalysis();

    // 获取所有测试结果
    const QVector<AlgorithmResult>& results() const { return m_results; }

    // 根据指定指标对结果进行排名
    QVector<AlgorithmResult> rankBy(const QString& metric) const;

signals:
    // 测试进度更新（0-100）
    void progressChanged(int percent);
    // 单个算法测试完成
    void algorithmFinished(const AlgorithmResult& result);
    // 所有测试完成
    void analysisFinished();
    // 错误信息
    void errorOccurred(const QString& error);

private slots:
    void doAnalysis();

private:
    // 生成随机测试数据
    QVector<int> generateTestData() const;
    // 运行单个算法测试
    AlgorithmResult runAlgorithm(SortAlgorithmBase* algorithm, const QVector<int>& data);

    int m_dataSize{10000};
    QVector<int> m_algorithmIndices;
    QVector<AlgorithmResult> m_results;
    bool m_stopRequested{false};
    // 保留对后台任务的引用以便可取消或等待
    QFuture<void> m_future;
    QFutureWatcher<void> *m_watcher{nullptr};
};

