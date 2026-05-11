#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>
#include "datahandler.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class PlotWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onModeChanged(int index);
    void onNextFile();
    void onPrevFile();
    void loadCurrentFile();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    Ui::MainWindow *ui;
    DataHandler m_dataHandler;
    PlotWidget* m_plotWidget;
    
    QStringList m_slopeFiles;
    QStringList m_accumFiles;
    int m_currentFileIndex;
    DataHandler::Mode m_currentMode;
    
    QString m_slopePath;
    QString m_accumPath;
    
    void loadConfig();
    void scanFiles();
    void updateStatusBar();
};

#endif // MAINWINDOW_H
