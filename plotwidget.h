#ifndef PLOTWIDGET_H
#define PLOTWIDGET_H

#include <QWidget>
#include <QVector>
#include "datahandler.h"

class QChartView;
class QChart;
class QLineSeries;
class QValueAxis;

class PlotWidget : public QWidget {
    Q_OBJECT

public:
    explicit PlotWidget(QWidget *parent = nullptr);
    
    void updateData(const QVector<DataPoint>& rawData, const QVector<DataPoint>& processedData);
    void clearData();

private:
    QChartView* m_chartViewXt;
    QChartView* m_chartViewVt;
    QChartView* m_chartViewVx;
    QChartView* m_chartViewAx;
    
    QLineSeries* m_rawXtSeries;
    QLineSeries* m_procXtSeries;
    QLineSeries* m_rawVtSeries;
    QLineSeries* m_procVtSeries;
    QLineSeries* m_rawVxSeries;
    QLineSeries* m_procVxSeries;
    QLineSeries* m_rawAxSeries;
    QLineSeries* m_procAxSeries;
    
    void setupCharts();
};

#endif // PLOTWIDGET_H
