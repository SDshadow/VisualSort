#pragma once

#include <QWidget>

namespace Ui {
class AnalyzeUI;
}

class AnalyzeUI : public QWidget
{
    Q_OBJECT

public:
    explicit AnalyzeUI(QWidget *parent = nullptr);
    ~AnalyzeUI();

private:
    void init();
    
private:
    Ui::AnalyzeUI *ui;

};

