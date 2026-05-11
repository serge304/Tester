#include "plotwidget.h"
#include <QHBoxLayout>
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QValueAxis>
#include <QLabel>

PlotWidget::PlotWidget(QWidget *parent) : QWidget(parent) {
    m_rawXtSeries = nullptr;
    m_procXtSeries = nullptr;
    m_rawVtSeries = nullptr;
    m_procVtSeries = nullptr;
    m_rawVxSeries = nullptr;
    m_procVxSeries = nullptr;
    m_rawAxSeries = nullptr;
    m_procAxSeries = nullptr;
    
    setupCharts();
}

void PlotWidget::setupCharts() {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(5);
    layout->setContentsMargins(5, 5, 5, 5);
    
    // Create chart views for x(t), v(t), v(x), a(x)
    auto createChart = [this](const QString& title, QLineSeries*& rawSeries, QLineSeries*& procSeries) -> QChartView* {
        QChart* chart = new QChart();
        chart->setTitle(title);
        chart->legend()->hide();
        
        rawSeries = new QLineSeries();
        rawSeries->setName("Raw");
        rawSeries->setColor(Qt::blue);
        
        procSeries = new QLineSeries();
        procSeries->setName("Processed");
        procSeries->setColor(Qt::red);
        
        chart->addSeries(rawSeries);
        chart->addSeries(procSeries);
        
        QValueAxis* axisX = new QValueAxis();
        axisX->setTitleText("t");
        chart->addAxis(axisX, Qt::AlignBottom);
        rawSeries->attachAxis(axisX);
        procSeries->attachAxis(axisX);
        
        QValueAxis* axisY = new QValueAxis();
        chart->addAxis(axisY, Qt::AlignLeft);
        rawSeries->attachAxis(axisY);
        procSeries->attachAxis(axisY);
        
        QChartView* chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        return chartView;
    };
    
    m_chartViewXt = createChart("x(t)", m_rawXtSeries, m_procXtSeries);
    auto axesXt = m_chartViewXt->chart()->axes(Qt::Vertical);
    if (!axesXt.isEmpty()) axesXt.first()->setTitleText("x");
    
    m_chartViewVt = createChart("v(t)", m_rawVtSeries, m_procVtSeries);
    auto axesVt = m_chartViewVt->chart()->axes(Qt::Vertical);
    if (!axesVt.isEmpty()) axesVt.first()->setTitleText("v");
    
    m_chartViewVx = createChart("v(x)", m_rawVxSeries, m_procVxSeries);
    auto axesVxBottom = m_chartViewVx->chart()->axes(Qt::Horizontal);
    if (!axesVxBottom.isEmpty()) axesVxBottom.first()->setTitleText("x");
    auto axesVxLeft = m_chartViewVx->chart()->axes(Qt::Vertical);
    if (!axesVxLeft.isEmpty()) axesVxLeft.first()->setTitleText("v");
    
    m_chartViewAx = createChart("a(x)", m_rawAxSeries, m_procAxSeries);
    auto axesAxBottom = m_chartViewAx->chart()->axes(Qt::Horizontal);
    if (!axesAxBottom.isEmpty()) axesAxBottom.first()->setTitleText("x");
    auto axesAxLeft = m_chartViewAx->chart()->axes(Qt::Vertical);
    if (!axesAxLeft.isEmpty()) axesAxLeft.first()->setTitleText("a");
    
    layout->addWidget(m_chartViewXt);
    layout->addWidget(m_chartViewVt);
    layout->addWidget(m_chartViewVx);
    layout->addWidget(m_chartViewAx);
}

void PlotWidget::updateData(const QVector<DataPoint>& rawData, const QVector<DataPoint>& processedData) {
    m_rawXtSeries->clear();
    m_procXtSeries->clear();
    m_rawVtSeries->clear();
    m_procVtSeries->clear();
    m_rawVxSeries->clear();
    m_procVxSeries->clear();
    m_rawAxSeries->clear();
    m_procAxSeries->clear();
    
    // Plot x(t) and v(t) for raw data
    for (const auto& dp : rawData) {
        if (dp.hasX) {
            m_rawXtSeries->append(dp.t, dp.x);
        }
        if (dp.hasV) {
            m_rawVtSeries->append(dp.t, dp.v);
        }
        if (dp.hasX && dp.hasV) {
            m_rawVxSeries->append(dp.x, dp.v);
        }
        if (dp.hasX) {
            m_rawAxSeries->append(dp.x, dp.a);
        }
    }
    
    // Plot processed data
    for (const auto& dp : processedData) {
        if (dp.hasX) {
            m_procXtSeries->append(dp.t, dp.x);
        }
        if (dp.hasV) {
            m_procVtSeries->append(dp.t, dp.v);
        }
        if (dp.hasX && dp.hasV) {
            m_procVxSeries->append(dp.x, dp.v);
        }
        if (dp.hasX) {
            m_procAxSeries->append(dp.x, dp.a);
        }
    }
    
    // Auto-scale axes
    auto rescaleAxis = [](QChart* chart, Qt::Orientation orient) {
        QList<QAbstractSeries*> seriesList = chart->series();
        if (seriesList.isEmpty()) return;
        
        qreal minX = std::numeric_limits<qreal>::max();
        qreal maxX = std::numeric_limits<qreal>::lowest();
        qreal minY = std::numeric_limits<qreal>::max();
        qreal maxY = std::numeric_limits<qreal>::lowest();
        
        for (auto* s : seriesList) {
            QLineSeries* ls = qobject_cast<QLineSeries*>(s);
            if (!ls || ls->count() == 0) continue;
            for (int i = 0; i < ls->count(); ++i) {
                QPointF p = ls->at(i);
                minX = qMin(minX, p.x());
                maxX = qMax(maxX, p.x());
                minY = qMin(minY, p.y());
                maxY = qMax(maxY, p.y());
            }
        }
        
        QList<QAbstractAxis*> abstractAxes = chart->axes(orient);
        for (QAbstractAxis* absAxis : abstractAxes) {
            QValueAxis* axis = qobject_cast<QValueAxis*>(absAxis);
            if (!axis) continue;
            if (orient == Qt::Horizontal) {
                if (minX != maxX) axis->setRange(minX, maxX);
            } else {
                if (minY != maxY) axis->setRange(minY, maxY);
            }
        }
    };
    
    rescaleAxis(m_chartViewXt->chart(), Qt::Horizontal);
    rescaleAxis(m_chartViewXt->chart(), Qt::Vertical);
    rescaleAxis(m_chartViewVt->chart(), Qt::Horizontal);
    rescaleAxis(m_chartViewVt->chart(), Qt::Vertical);
    rescaleAxis(m_chartViewVx->chart(), Qt::Horizontal);
    rescaleAxis(m_chartViewVx->chart(), Qt::Vertical);
    rescaleAxis(m_chartViewAx->chart(), Qt::Horizontal);
    rescaleAxis(m_chartViewAx->chart(), Qt::Vertical);
}

void PlotWidget::clearData() {
    m_rawXtSeries->clear();
    m_procXtSeries->clear();
    m_rawVtSeries->clear();
    m_procVtSeries->clear();
    m_rawVxSeries->clear();
    m_procVxSeries->clear();
    m_rawAxSeries->clear();
    m_procAxSeries->clear();
}
