#include "SortObject.h"
#include "SortProfiler.h"

SortObject::SortObject(QObject *parent)
    : QObject(parent)
{
    m_profiler = new SortProfiler(this);

}

bool SortObject::getRunFlag() const
{
    return runFlag;
}

void SortObject::setRunFlag(bool flag)
{
    if (runFlag == flag) {
        return;
    }
    runFlag = flag;
    emit runFlagChanged(flag);
}

SortProfiler *SortObject::profiler() const
{
    return m_profiler;
}
