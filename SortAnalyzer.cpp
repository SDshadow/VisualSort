#include "SortAnalyzer.h"
#include <QRandomGenerator>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>
#include <QDebug>

#include <QStringList>

SortAnalyzer::SortAnalyzer(QObject *parent)
    : QObject(parent)
    , m_dataSize(10000)
    , m_stopRequested(false)
{
    // 不再创建专用线程，使用 QtConcurrent 的线程池
}

SortAnalyzer::~SortAnalyzer()
{
    stopAnalysis();
}

void SortAnalyzer::setAlgorithmIndices(const QVector<int>& indices)
{
    m_algorithmIndices = indices;
}

void SortAnalyzer::startAnalysis()
{
    // 停止之前的测试（如果有）
    stopAnalysis();
    m_stopRequested = false;
    m_results.clear();
    // 使用 QtConcurrent 在后台线程执行分析，并保留 QFuture 以便管理
    m_future = QtConcurrent::run([this]() {
        doAnalysis();
    });
    if (!m_watcher) {
        m_watcher = new QFutureWatcher<void>(this);
        connect(m_watcher, &QFutureWatcher<void>::finished, this, [this]() {
            // 在任务完成时可以做额外处理（如果需要）
        });
    }
    m_watcher->setFuture(m_future);
}

void SortAnalyzer::stopAnalysis()
{
    m_stopRequested = true;
}

void SortAnalyzer::doAnalysis()
{
    if (m_dataSize <= 0) {
        emit errorOccurred("数据大小必须大于0");
        return;
    }

    // 生成测试数据
    QVector<int> testData = generateTestData();
    if (testData.isEmpty()) {
        emit errorOccurred("生成测试数据失败");
        return;
    }

    // 遍历每个算法
    int total = m_algorithmIndices.size();
    for (int i = 0; i < total; ++i) {
        if (m_stopRequested) break;

        int algoIndex = m_algorithmIndices[i];
        SortAlgorithmBase* algorithm = nullptr;
        switch (algoIndex) {
        case 0: algorithm = new BubbleSortAlgorithm(); break;
        case 1: algorithm = new SelectionSortAlgorithm(); break;
        case 2: algorithm = new InsertionSortAlgorithm(); break;
        case 3: algorithm = new QuickSortAlgorithm(); break;
        case 4: algorithm = new ShellSortAlgorithm(); break;
        default: break;
        }
        if (!algorithm) continue;

        AlgorithmResult result = runAlgorithm(algorithm, testData);
        delete algorithm;

        m_results.append(result);
        emit algorithmFinished(result);
        emit progressChanged((i + 1) * 100 / total);
    }

    emit analysisFinished();
}

QVector<int> SortAnalyzer::generateTestData() const
{
    QVector<int> data(m_dataSize);
    for (int i = 0; i < m_dataSize; ++i) {
        data[i] = QRandomGenerator::global()->bounded(1, m_dataSize * 2);
    }
    return data;
}

QStringList SortAnalyzer::availableAlgorithmNames() const
{
    // 与 switch 中的索引保持一致
    return {"冒泡排序", "选择排序", "插入排序", "快速排序", "希尔排序"};
}

AlgorithmResult SortAnalyzer::runAlgorithm(SortAlgorithmBase* algorithm, const QVector<int>& data)
{
    AlgorithmResult result;
    result.algorithmName = algorithm->name();
    result.dataSize = data.size();
    result.success = false;

    // 复制数据，因为排序会修改原数组
    QVector<int> copy = data;
    try {
        algorithm->sort(copy);
        result.metrics = algorithm->metrics();
        // 验证排序结果是否正确
        bool sorted = true;
        for (int i = 1; i < copy.size(); ++i) {
            if (copy[i] < copy[i - 1]) {
                sorted = false;
                break;
            }
        }
        result.success = sorted;
    } catch (const std::exception& e) {
        qWarning() << "算法" << algorithm->name() << "执行异常:" << e.what();
        result.success = false;
    }
    return result;
}

QVector<AlgorithmResult> SortAnalyzer::rankBy(const QString& metric) const
{
    QVector<AlgorithmResult> sorted = m_results;
    if (metric == "runTimeNs") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.runTimeNs < b.metrics.runTimeNs;
                  });
    } else if (metric == "comparisonCount") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.comparisonCount < b.metrics.comparisonCount;
                  });
    } else if (metric == "swapCount") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.swapCount < b.metrics.swapCount;
                  });
    } else if (metric == "memoryUsage") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.memoryUsage < b.metrics.memoryUsage;
                  });
    } else if (metric == "functionCallCount") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.functionCallCount < b.metrics.functionCallCount;
                  });
    } else if (metric == "loopCount") {
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.loopCount < b.metrics.loopCount;
                  });
    } else {
        // 默认按运行时间排名
        std::sort(sorted.begin(), sorted.end(),
                  [](const AlgorithmResult& a, const AlgorithmResult& b) {
                      return a.metrics.runTimeNs < b.metrics.runTimeNs;
                  });
    }
    return sorted;
}

