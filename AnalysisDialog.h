#pragma once

#include <QDialog>
#include <QStandardItemModel>
#include "SortAnalyzer.h"
#include "AnalyzeUI.h"

class AnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AnalysisDialog(QWidget *parent = nullptr);
    ~AnalysisDialog();

private slots:
    void onStartButtonClicked();
    void onStopButtonClicked();
    void onAlgorithmSelectionChanged();
    void onDataSizeChanged(int value);
    void onAlgorithmFinished(const AlgorithmResult& result);
    void onAnalysisFinished();
    void onProgressChanged(int percent);
    void onErrorOccurred(const QString& error);
    void onRankingMetricChanged(const QString& metric);

private:
    void setupUI();
    void populateAlgorithmList();
    void updateResultTable();
    void showChart();
    void connectSignals();

    AnalyzeUI *m_ui;
    SortAnalyzer* m_analyzer;
    QStandardItemModel* m_resultModel;
    QVector<AlgorithmResult> m_results;
};

// class AnalysisDialog : public QWidget
// {
//     Q_OBJECT

// public:
//     explicit AnalysisDialog(QWidget *parent = nullptr);
//     ~AnalysisDialog();
//     void StartAnalyze();
// public slots:
//     void OnStartButtonClicked();
// private:
//     QPushButton *startButton;
// };

