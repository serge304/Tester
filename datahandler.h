#ifndef DATAHANDLER_H
#define DATAHANDLER_H

#include <QString>
#include <QVector>
#include <QDateTime>

struct DataPoint {
    double x;       // coordinate
    double v;       // velocity
    double t;       // time (absolute or delta depending on format)
    double a;       // acceleration (computed)
    bool hasX;      // flag if x is valid
    bool hasV;      // flag if v is valid
};

class DataHandler {
public:
    enum Mode {
        MODE_SLOPE,
        MODE_ACCUM,
        MODE_ACCUM_RT
    };

    DataHandler();
    
    bool loadFile(const QString& filePath, Mode mode);
    QVector<DataPoint> getRawData() const;
    QVector<DataPoint> getProcessedData() const;
    
    static QVector<DataPoint> processSlope(const QVector<DataPoint>& raw);
    static QVector<DataPoint> processAccum(const QVector<DataPoint>& raw);
    static QVector<DataPoint> processAccumRt(const QVector<DataPoint>& raw);

private:
    QVector<DataPoint> m_rawData;
    QVector<DataPoint> m_processedData;
    Mode m_currentMode;
    
    bool parseSlopeFormat(const QString& filePath);
    bool parseAccumFormat(const QString& filePath);
};

#endif // DATAHANDLER_H
