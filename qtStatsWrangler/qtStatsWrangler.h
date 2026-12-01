#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_qtStatsWrangler.h"
#include <QStringListModel>
#include <QLineSeries>
#include <QScatterSeries>
#include <QBarSeries>
#include <QBarSet>
#include <QValueAxis>
#include <vector>
#include <cmath>
#include <string>
#include <algorithm>
#include "statRunner.h"

class qtStatsWrangler : public QMainWindow
{
    Q_OBJECT

public:
    qtStatsWrangler(QWidget *parent = nullptr);
    ~qtStatsWrangler();
    void refreshPointsList();
    statRunner* SR;

private:
    Ui::qtStatsWranglerClass ui;
    std::vector<pt2d> dPoints = {};
    std::vector<pt2d> dPointsAveraged = {};
    QStringListModel dPointsModel;

    QScatterSeries* seriesMain;
    QChart* chart;
    QValueAxis* axisX, * axisY;

    QLineSeries* seriesMainAvg;

    QLineSeries* seriesBars;
    QChart* chartBars;
    QValueAxis* axisBarsX, * axisBarsY;

    int getPtListSelection();
    pt2d getPointText();
    void refreshChart();
    void slapToLog(QString txt);

private slots: 
    void butAddClick();
    void butUpdClick();
    void butDelClick();
    void butStatsClick();
    void ptListClick();
    void butClearLogClick();
};

