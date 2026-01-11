#include "AnalysisDialog.h"
#include "AnalyzeUI.h"
#include <QCheckBox>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QProgressBar>
#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QRegularExpression>

AnalysisDialog::AnalysisDialog(QWidget *parent)
    : QDialog(parent)
    , m_ui(nullptr)
    , m_analyzer(new SortAnalyzer(this))
    , m_resultModel(new QStandardItemModel(this))
{
    setupUI();
    populateAlgorithmList();
    connectSignals();
}

AnalysisDialog::~AnalysisDialog()
{
    delete m_ui;
}

void AnalysisDialog::setupUI()
{
    // 使用 AnalyzeUI (.ui) 来构建界面
    m_ui = new AnalyzeUI(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_ui);
    setLayout(mainLayout);
    setWindowTitle("排序算法性能分析");
    resize(1000, 600);
    // 样式保留，以便界面风格一致
//     setStyleSheet(R"=====(
// /* 主体 */
// *{
// color:rgb(220, 220, 220);
// }
// QMainWindow,#centralwidget,QDialog{
// background:black;
// }
// #centralwidget>QWidget{
// border:1px solid rgb(128, 128, 128);
// }
// /* 省略其余样式以保持简洁（保留原样式可按需恢复） */
//     )=====");

    // 将 AnalyzeUI 的控件连接到逻辑槽
    if (auto sb = m_ui->findChild<QPushButton*>("startButton"))
        connect(sb, &QPushButton::clicked, this, &AnalysisDialog::onStartButtonClicked);
    if (auto pb = m_ui->findChild<QPushButton*>("stopButton"))
        connect(pb, &QPushButton::clicked, this, &AnalysisDialog::onStopButtonClicked);
    if (auto combo = m_ui->findChild<QComboBox*>("rankingComboBox"))
        connect(combo, &QComboBox::currentTextChanged, this, &AnalysisDialog::onRankingMetricChanged);

    // 将数据量 spinBox 的值变化与分析器连接，保证设置同步
    if (auto ds = m_ui->findChild<QSpinBox*>("spinBox"))
        connect(ds, QOverload<int>::of(&QSpinBox::valueChanged), this, &AnalysisDialog::onDataSizeChanged);
}

void AnalysisDialog::populateAlgorithmList()
{
    // 从 SortAnalyzer 获取算法列表，避免在 UI 层硬编码
    QStringList algorithmNames = m_analyzer ? m_analyzer->availableAlgorithmNames() : QStringList();
    // 找到算法分组框（优先使用 .ui 中定义的 groupBox）
    QGroupBox *groupBox = m_ui ? m_ui->findChild<QGroupBox*>("groupBox") : nullptr;
    if (!groupBox) return;
    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(groupBox->layout());
    if (!layout) return;
    // 清除现有复选框（如果有）
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    // 创建复选框
    for (int i = 0; i < algorithmNames.size(); ++i) {
        QCheckBox *checkBox = new QCheckBox(algorithmNames[i], groupBox);
        checkBox->setChecked(true);
        layout->addWidget(checkBox);
    }
}

void AnalysisDialog::connectSignals()
{
    connect(m_analyzer, &SortAnalyzer::algorithmFinished,
            this, &AnalysisDialog::onAlgorithmFinished);
    connect(m_analyzer, &SortAnalyzer::analysisFinished,
            this, &AnalysisDialog::onAnalysisFinished);
    connect(m_analyzer, &SortAnalyzer::progressChanged,
            this, &AnalysisDialog::onProgressChanged);
    connect(m_analyzer, &SortAnalyzer::errorOccurred,
            this, &AnalysisDialog::onErrorOccurred);
}

void AnalysisDialog::onStartButtonClicked()
{
    // 收集选中的算法索引
    QVector<int> indices;
    QGroupBox *groupBox = m_ui ? m_ui->findChild<QGroupBox*>("groupBox") : nullptr;
    if (groupBox) {
        QList<QCheckBox*> checkBoxes = groupBox->findChildren<QCheckBox*>();
        for (int i = 0; i < checkBoxes.size(); ++i) {
            if (checkBoxes[i]->isChecked()) {
                indices.append(i);
            }
        }
    }
    if (indices.isEmpty()) {
        QMessageBox::warning(this, "警告", "请至少选择一个排序算法");
        return;
    }
    // 在开始新一轮分析前清除上一次的结果（表格、进度条、结果模型）
    QTableWidget *table = m_ui ? m_ui->findChild<QTableWidget*>("resultTable") : nullptr;
    if (table) {
        table->clearContents();
        table->setRowCount(0);
    }
    QProgressBar *progressBar = m_ui ? m_ui->findChild<QProgressBar*>("progressBar") : nullptr;
    if (progressBar) {
        progressBar->setValue(0);
    }
    if (m_resultModel) {
        m_resultModel->clear();
    }

    m_analyzer->setAlgorithmIndices(indices);
    // 从界面读取数据量并设置给分析器
    QSpinBox *spinBox = m_ui ? m_ui->findChild<QSpinBox*>("spinBox") : nullptr;
    if (spinBox) m_analyzer->setDataSize(spinBox->value());
    m_analyzer->startAnalysis();
    // 更新按钮状态
    QPushButton *startButton = m_ui ? m_ui->findChild<QPushButton*>("startButton") : nullptr;
    QPushButton *stopButton = m_ui ? m_ui->findChild<QPushButton*>("stopButton") : nullptr;
    if (startButton) startButton->setEnabled(false);
    if (stopButton) stopButton->setEnabled(true);
}

void AnalysisDialog::onStopButtonClicked()
{
    m_analyzer->stopAnalysis();
    QPushButton *startButton = m_ui ? m_ui->findChild<QPushButton*>("startButton") : nullptr;
    QPushButton *stopButton = m_ui ? m_ui->findChild<QPushButton*>("stopButton") : nullptr;
    if (startButton) startButton->setEnabled(true);
    if (stopButton) stopButton->setEnabled(false);
}

void AnalysisDialog::onAlgorithmSelectionChanged()
{
    // 当复选框状态改变时，可以更新一些状态
    Q_UNUSED(this); // 消除未使用参数警告（该函数无参数）
}

void AnalysisDialog::onDataSizeChanged(int value)
{
    m_analyzer->setDataSize(value);
}

void AnalysisDialog::onAlgorithmFinished(const AlgorithmResult& result)
{
    // 将结果添加到表格中
    QTableWidget *table = m_ui ? m_ui->findChild<QTableWidget*>("resultTable") : nullptr;
    if (!table) return;
    int row = table->rowCount();
    table->insertRow(row);
    table->setItem(row, 0, new QTableWidgetItem(result.algorithmName));
    table->setItem(row, 1, new QTableWidgetItem(QString::number(result.metrics.runTimeNs / 1e6, 'f', 3)));
    table->setItem(row, 2, new QTableWidgetItem(QString::number(result.metrics.comparisonCount)));
    table->setItem(row, 3, new QTableWidgetItem(QString::number(result.metrics.swapCount)));
    table->setItem(row, 4, new QTableWidgetItem(QString::number(result.metrics.memoryUsage / 1024.0, 'f', 2)));
    table->setItem(row, 5, new QTableWidgetItem(result.metrics.stable ? "是" : "否"));
    table->setItem(row, 6, new QTableWidgetItem(QString::number(result.metrics.functionCallCount)));
    table->setItem(row, 7, new QTableWidgetItem(QString::number(result.metrics.loopCount)));
    table->setItem(row, 8, new QTableWidgetItem(QString::number(result.metrics.maxNestingDepth)));
}

void AnalysisDialog::onAnalysisFinished()
{
    QMessageBox::information(this, "完成", "性能测试完成");
    QPushButton *startButton = m_ui ? m_ui->findChild<QPushButton*>("startButton") : nullptr;
    QPushButton *stopButton = m_ui ? m_ui->findChild<QPushButton*>("stopButton") : nullptr;
    if (startButton) startButton->setEnabled(true);
    if (stopButton) stopButton->setEnabled(false);
    // 更新排名
    onRankingMetricChanged("运行时间");
}

void AnalysisDialog::onProgressChanged(int percent)
{
    QProgressBar *progressBar = m_ui ? m_ui->findChild<QProgressBar*>("progressBar") : nullptr;
    if (progressBar) {
        progressBar->setValue(percent);
    }
}

void AnalysisDialog::onErrorOccurred(const QString& error)
{
    QMessageBox::critical(this, "错误", error);
}

void AnalysisDialog::onRankingMetricChanged(const QString& metric)
{
    // 根据指标对结果进行数值排序并更新表格顺序
    QTableWidget *table = m_ui ? m_ui->findChild<QTableWidget*>("resultTable") : nullptr;
    if (!table) return;

    int column = -1;
    if (metric == "运行时间") column = 1;
    else if (metric == "比较次数") column = 2;
    else if (metric == "交换次数") column = 3;
    else if (metric == "内存使用") column = 4;
    else if (metric == "函数调用次数") column = 6;
    else if (metric == "循环次数") column = 7;
    else {
        // 未识别的指标，保持原样
        return;
    }

    struct RowData {
        double key;
        QStringList cells;
    };

    QVector<RowData> rows;
    int rcount = table->rowCount();
    int ccount = table->columnCount();
    QRegularExpression re("[^0-9\\.-]");

    for (int r = 0; r < rcount; ++r) {
        QString keyText;
        QTableWidgetItem *keyItem = table->item(r, column);
        if (keyItem) keyText = keyItem->text();
        QString cleaned = keyText;
        cleaned.remove(re);
        bool ok = false;
        double key = cleaned.toDouble(&ok);
        if (!ok) key = 0.0;

        QStringList cells;
        for (int c = 0; c < ccount; ++c) {
            QTableWidgetItem *it = table->item(r, c);
            cells << (it ? it->text() : QString());
        }
        rows.append({key, cells});
    }

    std::sort(rows.begin(), rows.end(), [](const RowData &a, const RowData &b) {
        return a.key < b.key;
    });

    // 重新填充表格
    table->setSortingEnabled(false);
    table->clearContents();
    table->setRowCount(0);
    for (const RowData &rd : rows) {
        int nr = table->rowCount();
        table->insertRow(nr);
        for (int c = 0; c < rd.cells.size(); ++c) {
            table->setItem(nr, c, new QTableWidgetItem(rd.cells[c]));
        }
    }
}

void AnalysisDialog::updateResultTable()
{
    // 更新表格内容
    Q_UNUSED(this);
}

void AnalysisDialog::showChart()
{
    // 显示图表（可选）
    Q_UNUSED(this);
}

