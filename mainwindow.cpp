#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "plotwidget.h"
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QStatusBar>
#include <QKeyEvent>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_currentFileIndex(0)
    , m_currentMode(DataHandler::MODE_SLOPE)
{
    ui->setupUi(this);
    
    // Create plot widget
    m_plotWidget = new PlotWidget(this);
    ui->plotContainer->setLayout(new QVBoxLayout());
    ui->plotContainer->layout()->setContentsMargins(0, 0, 0, 0);
    ui->plotContainer->layout()->addWidget(m_plotWidget);
    
    // Connect signals
    connect(ui->modeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onModeChanged);
    connect(ui->prevButton, &QPushButton::clicked, this, &MainWindow::onPrevFile);
    connect(ui->nextButton, &QPushButton::clicked, this, &MainWindow::onNextFile);
    
    // Load configuration
    loadConfig();
    scanFiles();
    
    // Set initial mode from config
    QString configMode;
    QSettings settings("config.ini", QSettings::IniFormat);
    configMode = settings.value("settings/mode", "slope").toString();
    if (configMode == "accum") {
        ui->modeComboBox->setCurrentIndex(1);
    } else if (configMode == "accum_rt") {
        ui->modeComboBox->setCurrentIndex(2);
    } else {
        ui->modeComboBox->setCurrentIndex(0);
    }
    
    // Load first file
    loadCurrentFile();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::loadConfig() {
    QSettings settings("config.ini", QSettings::IniFormat);
    m_slopePath = settings.value("paths/slope_path", "./data/slope").toString();
    m_accumPath = settings.value("paths/accum_path", "./data/accum").toString();
}

void MainWindow::scanFiles() {
    m_slopeFiles.clear();
    m_accumFiles.clear();
    
    // Scan slope files
    QDir slopeDir(m_slopePath);
    if (slopeDir.exists()) {
        QStringList filters;
        filters << "*.txt" << "*.dat" << "*.csv";
        slopeDir.setNameFilters(filters);
        slopeDir.setFilter(QDir::Files | QDir::Readable);
        QFileInfoList fileList = slopeDir.entryInfoList();
        for (const auto& fi : fileList) {
            m_slopeFiles.append(fi.absoluteFilePath());
        }
        m_slopeFiles.sort();
    }
    
    // Scan accum files
    QDir accumDir(m_accumPath);
    if (accumDir.exists()) {
        QStringList filters;
        filters << "*.txt" << "*.dat" << "*.csv";
        accumDir.setNameFilters(filters);
        accumDir.setFilter(QDir::Files | QDir::Readable);
        QFileInfoList fileList = accumDir.entryInfoList();
        for (const auto& fi : fileList) {
            m_accumFiles.append(fi.absoluteFilePath());
        }
        m_accumFiles.sort();
    }
}

void MainWindow::updateStatusBar() {
    QStringList* currentFiles = (m_currentMode == DataHandler::MODE_SLOPE) ? &m_slopeFiles : &m_accumFiles;
    if (currentFiles->isEmpty()) {
        statusBar()->showMessage("No files found in directory");
    } else if (m_currentFileIndex >= 0 && m_currentFileIndex < currentFiles->size()) {
        QString filePath = currentFiles->at(m_currentFileIndex);
        QFileInfo fi(filePath);
        statusBar()->showMessage(QString("File: %1 (%2/%3)").arg(filePath).arg(m_currentFileIndex + 1).arg(currentFiles->size()));
    } else {
        statusBar()->showMessage("No file selected");
    }
}

void MainWindow::onModeChanged(int index) {
    switch (index) {
    case 0:
        m_currentMode = DataHandler::MODE_SLOPE;
        break;
    case 1:
        m_currentMode = DataHandler::MODE_ACCUM;
        break;
    case 2:
        m_currentMode = DataHandler::MODE_ACCUM_RT;
        break;
    }
    
    m_currentFileIndex = 0;
    loadCurrentFile();
}

void MainWindow::onNextFile() {
    QStringList* currentFiles = (m_currentMode == DataHandler::MODE_SLOPE) ? &m_slopeFiles : &m_accumFiles;
    if (currentFiles->isEmpty()) return;
    
    m_currentFileIndex++;
    if (m_currentFileIndex >= currentFiles->size()) {
        m_currentFileIndex = 0;  // Wrap around
    }
    loadCurrentFile();
}

void MainWindow::onPrevFile() {
    QStringList* currentFiles = (m_currentMode == DataHandler::MODE_SLOPE) ? &m_slopeFiles : &m_accumFiles;
    if (currentFiles->isEmpty()) return;
    
    m_currentFileIndex--;
    if (m_currentFileIndex < 0) {
        m_currentFileIndex = currentFiles->size() - 1;  // Wrap around
    }
    loadCurrentFile();
}

void MainWindow::loadCurrentFile() {
    QStringList* currentFiles = (m_currentMode == DataHandler::MODE_SLOPE) ? &m_slopeFiles : &m_accumFiles;
    if (currentFiles->isEmpty()) {
        m_plotWidget->clearData();
        updateStatusBar();
        return;
    }
    
    if (m_currentFileIndex < 0 || m_currentFileIndex >= currentFiles->size()) {
        return;
    }
    
    QString filePath = currentFiles->at(m_currentFileIndex);
    bool success = m_dataHandler.loadFile(filePath, m_currentMode);
    
    if (success) {
        m_plotWidget->updateData(m_dataHandler.getRawData(), m_dataHandler.getProcessedData());
    } else {
        qWarning() << "Failed to load file:" << filePath;
        m_plotWidget->clearData();
    }
    
    updateStatusBar();
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Q) {
        onPrevFile();
    } else if (event->key() == Qt::Key_E) {
        onNextFile();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}
