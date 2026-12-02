#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_qtStatsWrangler.h"
#include <QStringListModel>
#include <QLineSeries>
#include <QScatterSeries>
#include <QBarSeries>
#include <QBarSet>
#include <QValueAxis>
#include <QFileDialog>
#include <QTextStream>
#include <QBuffer>
#include <QLocale>
#include <vector>
#include <cmath>
#include <string>
#include <algorithm>
#include "statRunner.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "splineSolver.h"
#include "mnkSolver.h"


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
    std::vector<pt2d> dPointsSpline = {};
    std::vector<pt2d> dPointsMNK = {};
    std::vector<pt2d> gaussPoints = {};
    double gaussPointsMax = 0;
    int mnkMode = 0;

    const QLocale& cLocale = QLocale::c();
    QString decimalPt = cLocale.decimalPoint();

    splineCoeffVec splCoeffs = {};
    ptVec dPointsAveragedForSpline = {};
    ptVec splinePoints = {};

    QStringListModel dPointsModel;

    QScatterSeries* seriesMain;
    QChart* chart;
    QValueAxis* axisX, * axisY;

    QLineSeries* seriesMainAvg;
    QLineSeries* seriesSpline;
    QLineSeries* seriesMNK;

    QLineSeries* seriesBars;
    QChart* chartBars;
    QValueAxis* axisBarsX, * axisBarsY;

    QLineSeries* seriesGauss;

    int getPtListSelection();
    pt2d getPointText();
    void refreshChart();
    void slapToLog(QString txt);
    void makeGaussPoints();
    void ptVectopt2dvec(const ptVec& ptv, std::vector<pt2d>& pt2dv);
    void pt2dVectoptVec(const std::vector<pt2d>& pt2dv, ptVec& ptv);
    void point2dtopt2dvec(const std::vector<point2d>& ptv, std::vector<pt2d>& pt2dv);
    void pt2dVectopoint2dVec(const std::vector<pt2d>& pt2dv, std::vector<point2d>& ptv);

private slots: 
    void butAddClick();
    void butUpdClick();
    void butDelClick();
    void butStatsClick();
    void butInterpClick();
    void ptListClick();
    void butClearLogClick();
    void openDataFile();
    void closeApp();
    void butMNKClick();
    void cbMNKSwitch();
};

