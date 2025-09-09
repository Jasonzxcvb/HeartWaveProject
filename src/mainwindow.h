#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include <string>
#include <algorithm>
#include "chartwidget.h"
#include "history.h"
#include <chrono>
#include <thread>
#include <stdlib.h>
#include <QTimer>
#include <QPixmap>
#include <QRegion>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    ChartWidget* chartwidget;
    bool power = true;
    int progress = 0;
    int progressOrient = 1;
    int challengeLevel = 1;
    int breathPacer = 10;
    int menuSelection = 0;
    int settingSelection = 0;
    int historySelection = 0;
    std::vector<int> backVector;
    const int INDEX_OF_CHART = 5;
    const int INDEX_OF_MENU = 1;
    const int INDEX_OF_SETTING = 4;
    const int INDEX_OF_HISTORY = 2;
    double battery;
    void updateBattery();
    
    void menuSelectColorHelper();
    void historyMenuColorHelper();
    void breathPacerInitial();
    void breathPacerUpdate();
    
    void update_ListView();
    void ViewHistory();
    void DeleteHistory();
    void ClearHistory();
    //void MergeVector();
    int histNum = 0;
    QVector<History*> historys;
    QStringList history_list;
    QTimer breathPacerTimer;

private slots:
    // Create slots for buttons here


    void on_back_btn_clicked();
    void on_menubtn_clicked();
    void on_up_btn_clicked();
    void on_select_btn_clicked();
    void on_left_btn_clicked();
    void on_right_btn_clicked();
    void on_down_btn_clicked();
    void on_onoff_btn_clicked();
    void on_charge_btn_clicked();
};
#endif // MAINWINDOW_H
