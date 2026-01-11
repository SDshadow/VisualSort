#include "AnalyzeUI.h"
#include "ui_AnalyzeUI.h"
#include "AnalysisDialog.h"

AnalyzeUI::AnalyzeUI(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AnalyzeUI)
{
    ui->setupUi(this);
    init();
}

AnalyzeUI::~AnalyzeUI()
{
    delete ui;
}

void AnalyzeUI::init()
{
    // 初始化排名下拉为默认第一个
    if (ui->rankingComboBox) ui->rankingComboBox->setCurrentIndex(0);

    // 结果表格设置为只读、整行选择，并清空行
    if (ui->resultTable) {
        ui->resultTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->resultTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->resultTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->resultTable->setRowCount(0);
    }

    // 进度条范围与初始值
    if (ui->progressBar) {
        ui->progressBar->setRange(0, 100);
        ui->progressBar->setValue(0);
    }

    // 启动/停止按钮初始状态
    if (ui->startButton) ui->startButton->setEnabled(true);
    if (ui->stopButton) ui->stopButton->setEnabled(false);

    // connect(ui->startButton, &QPushButton::clicked, this, &AnalysisDialog::OnStartButtonClicked);

}
