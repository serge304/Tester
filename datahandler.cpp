#include "datahandler.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QRegularExpression>

DataHandler::DataHandler() : m_currentMode(MODE_SLOPE) {}

bool DataHandler::loadFile(const QString& filePath, Mode mode) {
    m_currentMode = mode;
    m_rawData.clear();
    m_processedData.clear();
    
    bool success = false;
    if (mode == MODE_SLOPE) {
        success = parseSlopeFormat(filePath);
    } else {
        success = parseAccumFormat(filePath);
    }
    
    if (success) {
        // Process data based on mode
        switch (mode) {
        case MODE_SLOPE:
            m_processedData = processSlope(m_rawData);
            break;
        case MODE_ACCUM:
            m_processedData = processAccum(m_rawData);
            break;
        case MODE_ACCUM_RT:
            m_processedData = processAccumRt(m_rawData);
            break;
        }
    }
    
    return success;
}

QVector<DataPoint> DataHandler::getRawData() const {
    return m_rawData;
}

QVector<DataPoint> DataHandler::getProcessedData() const {
    return m_processedData;
}

bool DataHandler::parseSlopeFormat(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file:" << filePath;
        return false;
    }
    
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("#")) continue;
        
        QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        if (parts.size() >= 4) {
            DataPoint dp;
            dp.x = parts[0].toDouble();
            dp.v = parts[1].toDouble();
            qint64 seconds = parts[2].toLongLong();
            qint64 milliseconds = parts[3].toLongLong();
            dp.t = static_cast<double>(seconds) + static_cast<double>(milliseconds) / 1000.0;
            dp.hasX = true;
            dp.hasV = true;
            dp.a = 0.0;
            m_rawData.append(dp);
        }
    }
    
    file.close();
    return !m_rawData.isEmpty();
}

bool DataHandler::parseAccumFormat(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file:" << filePath;
        return false;
    }
    
    QTextStream in(&file);
    double currentTime = 0.0;
    double initialPos = 0.0;
    bool firstLine = true;
    
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("#")) continue;
        
        QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        
        if (firstLine && parts.size() >= 2) {
            // First line: initial_position velocity
            initialPos = parts[0].toDouble();
            double vel = parts[1].toDouble();
            
            DataPoint dp;
            dp.x = initialPos;
            dp.v = vel;
            dp.t = 0.0;
            dp.hasX = (dp.x != 0.0);
            dp.hasV = (dp.v != 0.0);
            dp.a = 0.0;
            m_rawData.append(dp);
            firstLine = false;
            continue;
        }
        
        if (parts.size() >= 3) {
            // Subsequent lines: time_delta coordinate velocity
            double dt = parts[0].toDouble();
            double coord = parts[1].toDouble();
            double vel = parts[2].toDouble();
            
            currentTime += dt;
            
            DataPoint dp;
            dp.x = coord;
            dp.v = vel;
            dp.t = currentTime;
            dp.hasX = (coord != 0.0);
            dp.hasV = (vel != 0.0);
            dp.a = 0.0;
            m_rawData.append(dp);
        }
    }
    
    file.close();
    return !m_rawData.isEmpty();
}

QVector<DataPoint> DataHandler::processSlope(const QVector<DataPoint>& raw) {
    // Placeholder - returns input as output for now
    // Will be replaced with actual processing logic later
    QVector<DataPoint> result = raw;
    
    // Compute delta time instead of absolute time for plotting
    if (result.size() > 1) {
        double firstT = result[0].t;
        for (int i = 0; i < result.size(); ++i) {
            result[i].t = result[i].t - firstT;
        }
    }
    
    // Compute acceleration a(x)
    for (int i = 1; i < result.size() - 1; ++i) {
        double dt = result[i+1].t - result[i-1].t;
        if (dt > 0) {
            double dv = result[i+1].v - result[i-1].v;
            result[i].a = dv / dt;
        }
    }
    
    return result;
}

QVector<DataPoint> DataHandler::processAccum(const QVector<DataPoint>& raw) {
    // Placeholder - returns input as output for now
    // Will be replaced with actual processing logic later
    QVector<DataPoint> result = raw;
    
    // Compute acceleration a(x)
    for (int i = 1; i < result.size() - 1; ++i) {
        double dt = result[i+1].t - result[i-1].t;
        if (dt > 0) {
            double dv = result[i+1].v - result[i-1].v;
            result[i].a = dv / dt;
        }
    }
    
    return result;
}

QVector<DataPoint> DataHandler::processAccumRt(const QVector<DataPoint>& raw) {
    // Placeholder - returns input as output for now
    // Will be replaced with actual processing logic later
    QVector<DataPoint> result = raw;
    
    // Compute acceleration a(x)
    for (int i = 1; i < result.size() - 1; ++i) {
        double dt = result[i+1].t - result[i-1].t;
        if (dt > 0) {
            double dv = result[i+1].v - result[i-1].v;
            result[i].a = dv / dt;
        }
    }
    
    return result;
}
