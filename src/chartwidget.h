#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QtCharts>
#include <QProgressBar>
#include <QLabel>
#include <string>
#include <chrono>
#include <thread>

using namespace QtCharts;
using namespace std;

class ChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ChartWidget(QWidget *parent = nullptr);
    void DrawLine(double* list,int length);
    void changeBreathPacer(int sec);
    void updateProgressBar(int);
    void updateCoherence(float);
    void updateLength(float);
    void updateAchievement(float);
    int* readFile(string);
    void UpdateSeries(double value, int length);

signals:

private:
    QChart* chart;
    QSplineSeries* series;
    QChartView* chartview;
    QProgressBar* progressbar;
    QLabel* coherence_label;
    QLabel* length_label;
    QLabel* achievement_label;
};

#endif // CHARTWIDGET_H
