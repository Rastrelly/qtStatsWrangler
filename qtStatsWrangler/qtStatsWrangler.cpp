#include "qtStatsWrangler.h"

qtStatsWrangler::qtStatsWrangler(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    setWindowFlag(Qt::CustomizeWindowHint);
    setWindowFlag(Qt::WindowCloseButtonHint);
    setWindowFlag(Qt::WindowMaximizeButtonHint);
    setWindowFlag(Qt::WindowCloseButtonHint);
    
    connect(ui.btnAdd, SIGNAL(clicked()), SLOT(butAddClick()));
    connect(ui.btnUpdate, SIGNAL(clicked()), SLOT(butUpdClick()));
    connect(ui.btnDelete, SIGNAL(clicked()), SLOT(butDelClick()));
    connect(ui.pointsList, SIGNAL(clicked(const QModelIndex&)),
        SLOT(ptListClick()));
    connect(ui.btnStats, SIGNAL(clicked()), SLOT(butStatsClick()));
    connect(ui.btnClearLog, SIGNAL(clicked()), SLOT(butClearLogClick()));   

    chart =         new QChart();
    seriesMain =    new QScatterSeries;
    seriesMainAvg = new QLineSeries;
    axisX =         new QValueAxis();
    axisY =         new QValueAxis();

    chartBars =     new QChart();
    seriesBars =    new QLineSeries();
    axisBarsX =     new QValueAxis();
    axisBarsY =     new QValueAxis();

    seriesMain->setName("data points");
    seriesMainAvg->setName("avg data");

    chart->addSeries(seriesMain);
    chart->addSeries(seriesMainAvg);
    chart->setTitle("Stats Charting");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->legend()->setMarkerShape(QLegend::MarkerShapeFromSeries);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    seriesMain->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    seriesMain->setMarkerSize(10.0);

    seriesMain->attachAxis(axisX);
    seriesMain->attachAxis(axisY);
    seriesMainAvg->attachAxis(axisX);
    seriesMainAvg->attachAxis(axisY);

    ui.chartView->setChart(chart);


    seriesBars->setName("diap spread");

    chartBars->addSeries(seriesBars);
    chartBars->setTitle("Data Ranges");
    chartBars->legend()->setVisible(false);

    chartBars->addAxis(axisBarsX, Qt::AlignBottom);
    chartBars->addAxis(axisBarsY, Qt::AlignLeft);

    seriesBars->attachAxis(axisBarsX);
    seriesBars->attachAxis(axisBarsY);

    ui.chartViewBlock->setChart(chartBars);

    //point list
    ui.pointsList->setModel(&dPointsModel);
    refreshPointsList();    

}

qtStatsWrangler::~qtStatsWrangler()
{}

pt2d qtStatsWrangler::getPointText()
{
    QString vx = ui.txtX->text();
    QString vy = ui.txtY->text();
    return { vx.toDouble(),vy.toDouble() };
}

void qtStatsWrangler::butAddClick()
{
    pt2d currDataPoint = getPointText();
    dPoints.push_back(currDataPoint);
    refreshPointsList();
}

void qtStatsWrangler::butUpdClick()
{
    int sl = getPtListSelection();
    dPoints[sl] = getPointText();
    refreshPointsList();
}

void qtStatsWrangler::butDelClick()
{
    int sl = getPtListSelection();
    dPoints.erase(dPoints.begin()+sl);
    refreshPointsList();
}

void qtStatsWrangler::butStatsClick()
{
    if (SR != nullptr) delete(SR);
    SR = nullptr;
    SR = new statRunner(dPoints);
    SR->calcUndefA();
    refreshChart();
    slapToLog("Uncertainty A = " + QString::number(SR->getUndefA()));
    slapToLog("Quad deviation = " + QString::number(SR->getYSigma()));
}

void qtStatsWrangler::butClearLogClick()
{
    ui.txtLog->clear();
}

int qtStatsWrangler::getPtListSelection()
{
    int sl = 0;
    if (ui.pointsList->currentIndex().isValid())
        sl = ui.pointsList->currentIndex().row();
    return sl;
}

void qtStatsWrangler::refreshPointsList()
{
    int sl = getPtListSelection();
    QStringList dPointsList = {};
    int cnt = 1;
    for (const pt2d& pt : dPoints)
    {
        dPointsList << QString::number(cnt) + ") "+
            QString::number(pt.x) + ";" + QString::number(pt.y) + ";";
        cnt++;
    }
    dPointsModel.setStringList(dPointsList);
    refreshChart();
}

void qtStatsWrangler::ptListClick()
{
    int sl = getPtListSelection();
    if (sl >= dPoints.size()) return;
    ui.txtX->setText(QString::number(dPoints[sl].x));
    ui.txtY->setText(QString::number(dPoints[sl].y));
}

void qtStatsWrangler::refreshChart()
{

    //main line

    seriesMain->clear();

    if (dPoints.size() < 2) return;

    double xmin = dPoints.front().x;
    double xmax = dPoints.front().x;

    for (const pt2d& cv : dPoints)
    {
        if (cv.x < xmin) xmin = cv.x;
        if (cv.x > xmax) xmax = cv.x;
    }

    xmin-=1;
    xmax+=1;

    double ymin = dPoints.front().y;
    double ymax = dPoints.front().y;

    for (const pt2d& cv : dPoints)
    {
        if (cv.y < ymin) ymin = cv.y;
        if (cv.y > ymax) ymax = cv.y;
    }

    ymin -= 1;
    ymax += 1;

    axisX->setRange(xmin, xmax);
    axisY->setRange(ymin, ymax);

    for (const pt2d& cv : dPoints)
    {
        seriesMain->append(QPointF(cv.x, cv.y));
    }

    //bars

    seriesBars->clear();
    
    std::vector<int> rangesHits = {};

    if (SR != nullptr)
    {
        SR->getRangeHits(rangesHits);
        SR->getAveragedDataSet(dPointsAveraged);
    }
    else return;

    if (rangesHits.size() <= 2) return;

    int maxBarsY = 0;
    for (int cv : rangesHits)
    {
        if (maxBarsY < cv) maxBarsY = cv;
    }

    axisBarsX->setRange(0, rangesHits.size()-1);
    axisBarsY->setRange(0, maxBarsY);

    for (int i=0; i<rangesHits.size(); i++)
    {
        seriesBars->append(QPoint(i,rangesHits[i]));
    }

    for (const pt2d& cv : dPointsAveraged)
    {
        seriesMainAvg->append(QPointF(cv.x, cv.y));
    }
}


void qtStatsWrangler::slapToLog(QString txt)
{
    ui.txtLog->append(txt + "\n");
}