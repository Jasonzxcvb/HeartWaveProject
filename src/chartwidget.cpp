#include "chartwidget.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <QDebug>
#include <string>

ChartWidget::ChartWidget(QWidget *parent) : QWidget(parent)
{
    //instance a chart table
    chart = new QChart();
    //hide legend
    chart->legend()->hide();
    //set white back ground theme
    chart->setTheme(QChart::ChartThemeLight);
    //set background shadow
//    chart->setDropShadowEnabled(true);

    chart->setMargins(QMargins(0,0,0,0));
    //instance a line series
    series = new QSplineSeries();
    series->setColor(QColor(0,100,255));
    //append QPoint for each

    //
//    series->setName("HeartWaveLine");
    series->setVisible(true);
//    series->setPointLabelsFormat("(@xPoint,@yPoint)");
//    series->setPointLabelsVisible(true);


    //add line series to chart
    chart->addSeries(series);

//    //set title
//    chart->setTitleBrush(QBrush(QColor(0,0,255)));
//    chart->setTitleFont(QFont("Airal"));

    QValueAxis *axisX = new QValueAxis;
    axisX->setGridLineVisible(false);   //hide the background grid;
    axisX->setLabelFormat("time");
    axisX->setRange(0,200);
    axisX->setLineVisible(false);
    QValueAxis *axisY = new QValueAxis;
    axisY->setGridLineVisible(false);
    axisY->setRange(0,100);
    axisY->setLabelFormat("value");
    axisY->setLineVisible(false);
    QFont font("Microsoft YaHei",6,QFont::Normal);
    axisX->setTitleFont(font);
    axisY->setTitleFont(font);
//    axisX->setTitleText("Time(s)");
//    axisY->setTitleText("");


    //set x and y axis with line series
    chart->setAxisX(axisX,series);
    chart->setAxisY(axisY,series);

    //instance chart view with chart table;
    chartview = new QChartView(chart);
    //make line more cruve
    chartview->setRenderHint(QPainter::Antialiasing);
    //main container
    QVBoxLayout *qvLayout = new QVBoxLayout(this);
    QFont font2("Microsoft YaHei",5,QFont::Normal);

    //instance label for number
    coherence_label=new QLabel("0.0",this);
    coherence_label->setFont(font2);
    length_label=new QLabel("00.00",this);
    length_label->setFont(font2);
    achievement_label=new QLabel("0.0",this);
    achievement_label->setFont(font2);

    //label container
    QHBoxLayout* qhLayout =new QHBoxLayout(this);
    QLabel* label1= new QLabel("Coherence",this);
    label1->setFont(font2);
    QLabel* label2= new QLabel("Length",this);
    label2->setFont(font2);
    QLabel* label3= new QLabel("Achievement",this);
    label3->setFont(font2);
    QVBoxLayout* qvLayout_coherence =new  QVBoxLayout(this);
    QVBoxLayout* qvLayout_length =new  QVBoxLayout(this);
    QVBoxLayout* qvLayout_achievement =new  QVBoxLayout(this);

    qvLayout_coherence->addWidget(label1);
    qvLayout_coherence->addWidget(coherence_label);

    qvLayout_length->addWidget(label2);
    qvLayout_length->addWidget(length_label);

    qvLayout_achievement->addWidget(label3);
    qvLayout_achievement->addWidget(achievement_label);

    qhLayout->addLayout(qvLayout_coherence);
    qhLayout->addLayout(qvLayout_length);
    qhLayout->addLayout(qvLayout_achievement);

    qvLayout->addLayout(qhLayout);
    //add chart to container;
    qvLayout->addWidget(chartview);

    //breath pacer
    progressbar = new QProgressBar(this);
    progressbar->setFixedHeight(10);
    progressbar->setRange(0,1000);
    progressbar->setFormat("");
    qvLayout->addWidget(progressbar);

    resize(560,300);
}

void ChartWidget::DrawLine(double* list,int length){
    series->clear();
    for(int i=0;i<length;i++){
        if(list[i]!=0){      
            series->append(i,list[i]);
        }
    }

//    for(int i=0;i<length;i++){
//            //append new line point;
//            series->append(pointlist[i]->x(),pointlist[i]->y());
//    }

    //for real time
//    //set min x axis
//    chart->axisX()->setMin();
//    //set max x axis
//    chart->axisX()->setMax();
}

void ChartWidget::UpdateSeries(double value, int length){
    series->append(length, value);
}

void ChartWidget::updateProgressBar(int sec){
    if(sec<=progressbar->maximum()){
        progressbar->setValue(sec);
    }
}

void ChartWidget::changeBreathPacer(int sec){
    progressbar->setRange(0,sec);
    progressbar->setValue(0);
}

void ChartWidget::updateCoherence(float c){
    coherence_label->setText(to_string(c).c_str());
}
void ChartWidget::updateLength(float l){
    length_label->setText(to_string(l).c_str());

}
void ChartWidget::updateAchievement(float a){
    achievement_label->setText(to_string(a).c_str());
}


int* ChartWidget::readFile(string filename){
    int index= 0;
    int* ylist = new int[200];
    ifstream file;
    file.open(filename,ios::in);
    qDebug()<<file.is_open();
    if(file.is_open()){
        string str;
        while(getline(file,str)){
            ylist[index]=__cxx11::stod(str);
            index++;
        }
    }else{
        qDebug()<<"open fail";
    }
    file.close();
    return ylist;
}
