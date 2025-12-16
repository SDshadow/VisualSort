#pragma once
#include <QObject>
#include <QElapsedTimer>
#include <QVector>
#include <QMap>
#include <QString>

struct SortProfile {
    QString name;
    qint64 durationMs{0};
    quint64 comparisons{0};
    quint64 swaps{0};
    quint64 functionCalls{0};
    quint64 loopCounts{0};
    int maxNestingDepth{0};
    quint64 peakMemoryBytes{0};
    bool stable{true};
};

class SortProfiler : public QObject
{
    Q_OBJECT
public:
    explicit SortProfiler(QObject *parent = nullptr);

    void start(const QString &name = QString());
    void stop();

    void incComparison(quint64 n = 1) { comparisons += n; }
    void incSwap(quint64 n = 1) { swaps += n; }
    void incFunctionCall(quint64 n = 1) { functionCalls += n; }
    void incLoopCount(quint64 n = 1) { loopCounts += n; }

    // Used by algorithms to indicate loop/function nesting level
    void enterNesting();
    void exitNesting();

    // Memory: attempt to sample current process memory (platform dependent)
    void sampleMemory();

    // Stability: record initial order and final array to determine stability for equal keys
    void recordInitialArray(const QVector<int> &arr);
    void recordFinalArray(const QVector<int> &arr);

    SortProfile snapshot() const;

    // Simple ranking helper: sort profiles by metric name ("time","comparisons","swaps",...)
    static QVector<SortProfile> rankProfiles(const QVector<SortProfile> &profiles,
                                             const QString &metric,
                                             bool ascending = true);

private:
    QElapsedTimer timer;
    QString currentName;
    quint64 comparisons{0};
    quint64 swaps{0};
    quint64 functionCalls{0};
    quint64 loopCounts{0};
    int currentNesting{0};
    int maxNesting{0};
    quint64 peakMemoryBytes{0};

    // for stability check: value -> queue of original positions
    QMap<int, QList<int>> initialPositions;
    bool stabilityDetected{true};
};
