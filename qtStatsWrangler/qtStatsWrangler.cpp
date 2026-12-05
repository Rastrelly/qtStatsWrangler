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
    connect(ui.btnInterp,SIGNAL(clicked()), SLOT(butInterpClick()));
    connect(ui.actionOpen, SIGNAL(triggered()), SLOT(openDataFile()));
    connect(ui.actionQuit, SIGNAL(triggered()), SLOT(closeApp()));
    connect(ui.btnMNK, SIGNAL(clicked()), SLOT(butMNKClick()));
    connect(ui.cbMNK, SIGNAL(currentIndexChanged()), SLOT(cbMNKSwitch()));    

    chart =         new QChart();
    seriesMain =    new QScatterSeries;
    seriesMainAvg = new QLineSeries;
    seriesSpline =  new QLineSeries;
    seriesMNK =     new QLineSeries;
    axisX =         new QValueAxis();
    axisY =         new QValueAxis();

    chartBars =     new QChart();
    seriesBars =    new QLineSeries();
    seriesGauss =   new QLineSeries();
    axisBarsX =     new QValueAxis();
    axisBarsY =     new QValueAxis();

    seriesMain->setName("data points");
    seriesMainAvg->setName("avg data");
    seriesSpline->setName("cub spline");
    seriesMNK->setName("regression line");

    chart->addSeries(seriesMain);
    chart->addSeries(seriesMainAvg);
    chart->addSeries(seriesSpline);
    chart->addSeries(seriesMNK);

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
    seriesSpline->attachAxis(axisX);
    seriesSpline->attachAxis(axisY);
    seriesMNK->attachAxis(axisX);
    seriesMNK->attachAxis(axisY);

    ui.chartView->setChart(chart);


    seriesBars->setName("diap spread");
    seriesGauss->setName("gauss distr");

    chartBars->addSeries(seriesBars);
    chartBars->addSeries(seriesGauss);
    chartBars->setTitle("Data Ranges");
    chartBars->legend()->setVisible(false);

    chartBars->addAxis(axisBarsX, Qt::AlignBottom);
    chartBars->addAxis(axisBarsY, Qt::AlignLeft);

    seriesBars->attachAxis(axisBarsX);
    seriesBars->attachAxis(axisBarsY);
    seriesGauss->attachAxis(axisBarsX);
    seriesGauss->attachAxis(axisBarsY);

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
    refreshPointsList();

    if (SR != nullptr) delete(SR);
    SR = nullptr;
    SR = new statRunner(dPoints);
    SR->setNRanges(ui.spBoxNRanges->value());
    SR->calcUndefA();
    SR->getAveragedDataSet(dPointsAveraged);
    makeGaussPoints();

    slapToLog("Processing " + QString::number(dPointsAveraged.size()) + " points for spline making...");

    pt2dVectoptVec(dPointsAveraged, dPointsAveragedForSpline); //convert to ptVec
    makeCubSplineCoeffs(dPointsAveragedForSpline,splCoeffs,true); //make coeffs

    slapToLog("Received " + QString::number(splCoeffs.size()) + " spline coeff sets...");

    calcSplinePoints(dPointsAveragedForSpline,splinePoints,500,true);
    ptVectopt2dvec(splinePoints, dPointsSpline);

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
    seriesMainAvg->clear();
    seriesSpline->clear();
    seriesMNK->clear();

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
    seriesGauss->clear();
    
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

    for (const pt2d& cv : dPointsSpline)
    {
        seriesSpline->append(QPointF(cv.x, cv.y));
    }

    for (const pt2d& cv : dPointsMNK)
    {
        seriesMNK->append(QPointF(cv.x, cv.y));
    }

    gaussPointsMax = gaussPoints.front().y;
    for (int i = 1; i < gaussPoints.size(); ++i)
    {
        if (gaussPoints[i].y > gaussPointsMax) gaussPointsMax = gaussPoints[i].y;
    }

    double gaussYCoeff = maxBarsY / gaussPointsMax;

    for (const pt2d& cv : gaussPoints)
    {
        seriesGauss->append(QPointF(cv.x, cv.y * gaussYCoeff));
    }

}


void qtStatsWrangler::slapToLog(QString txt)
{
    ui.txtLog->append(txt + "\n");
}

void qtStatsWrangler::openDataFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open"), "", tr("Data Files (*.csv)"));
    slapToLog("Trying to open: " + fileName);
    //slapToLog("Decimal pt = <" + decimalPt + ">");

    QFile qf(fileName);
    if (qf.open(QFile::ReadOnly)) 
    {
        dPoints.clear();
        while (!qf.atEnd())
        {
            QString cl = qf.readLine();

            if (cl.size() > 0)
            {
                QString cv = "";
                int v = 0;
                double vx = 0;
                double vy = 0;
                bool dump = false;
                bool canAddDC = true;
                for (int i = 0; i < cl.size(); i++)
                {  
                    QString cc = cl[i];                    
                    
                    if (cc != ";" && cc != " " && i != cl.size() - 1 && cc != "\n")
                    {         
                        bool ccIsNonNum = false;
                        QChar ch = cc[0];
                        //slapToLog(QString::number(i) + "]" + cc[0]);
                        if (ch.isDigit() == false)
                        {
                            ccIsNonNum = true;
                            //slapToLog("Non-num");
                        }

                        if (!ccIsNonNum)
                        {
                            cv += cc[0];
                            //slapToLog(cv);
                        }
                        else
                        {
                            if (cc[0] != '-' && canAddDC)
                            {
                                cv += decimalPt;
                                canAddDC = false;
                                //slapToLog("*" + cv + "*");
                            }
                            if (cc[0] == '-')
                            {
                                cv += cc[0];
                            }
                        }

                        dump = false;
                        
                    }
                    else if (i == cl.size() - 1)
                    {
                        cv += cc;
                        dump = true;
                    }
                    else
                    {
                        dump = true;
                    }
                    if (dump)
                    {
                        //slapToLog("Dumping cv: <" + cv + ">");
                        if (v == 0)
                        {
                            v++;
                            vx = cv.toDouble();
                        }
                        else if (v == 1)
                        {
                            v++;
                            vy = cv.toDouble();
                        }
                        else
                        {
                            v++;
                        }
                        cv = "";
                        canAddDC = true;
                    }
                }
                dPoints.push_back({vx,vy});
            }
        }
    }
    else
    {
        slapToLog("File was not read!");
    }
    refreshPointsList();
    refreshChart();
}

void qtStatsWrangler::closeApp()
{
    QApplication::quit();
}


void qtStatsWrangler::makeGaussPoints()
{
    gaussPoints.clear();
    int nStp = 100;
    int nr = ui.spBoxNRanges->value();
    double center = ((double)(nr - 1) / 2.0);
    double mu = center; //redundant for readability
    double variance = 1; //standard normal distr
    double step = (double)nr / (double)nStp;
    for (int i = 0; i <= nStp; ++i)
    {
        double cx = step * i;
        double cy = (1 / sqrt(2 * M_PI * variance)) * exp(-(pow(cx - mu, 2) / (2 * variance)));
        gaussPoints.push_back({cx,cy});
    }
}

void qtStatsWrangler::ptVectopt2dvec(const ptVec& ptv, std::vector<pt2d>& pt2dv)
{
    int l = ptv.size();
    pt2dv.resize(l);

    for (int i = 0; i < l; i++)
    {
        pt2dv[i] = { ptv[i].x,ptv[i].y };
    }
}

void qtStatsWrangler::pt2dVectoptVec(const std::vector<pt2d>& pt2dv, ptVec& ptv)
{
    int l = pt2dv.size();
    ptv.resize(l);

    for (int i = 0; i < l; i++)
    {
        ptv[i] = { pt2dv[i].x,pt2dv[i].y };
    }
}

void qtStatsWrangler::point2dtopt2dvec(const std::vector<point2d>& ptv, std::vector<pt2d>& pt2dv)
{
    int l = ptv.size();
    pt2dv.resize(l);

    for (int i = 0; i < l; i++)
    {
        pt2dv[i] = { ptv[i].x,ptv[i].y };
    }
}

void qtStatsWrangler::pt2dVectopoint2dVec(const std::vector<pt2d>& pt2dv, std::vector<point2d>& ptv)
{
    int l = pt2dv.size();
    ptv.resize(l);

    for (int i = 0; i < l; i++)
    {
        ptv[i] = { pt2dv[i].x,pt2dv[i].y };
    }
}

void qtStatsWrangler::butInterpClick()
{
    double interpX = ui.txtInterp->text().toDouble();
    double interpY = 0;
    ptVec splData = {};
    pt2dVectoptVec(dPointsAveraged, splData);
    getSplineInterpol(splData,splCoeffs,interpX,interpY);
    slapToLog("Interpolated result: " + QString::number(interpX) + "; " + QString::number(interpY));
}

void qtStatsWrangler::butMNKClick()
{
    slapToLog("MNK mode selected: " + QString::number(ui.cbMNK->currentIndex()));
    mnkMode = ui.cbMNK->currentIndex();
    std::vector<point2d> mnkData = {};
    pt2dVectopoint2dVec(dPointsAveraged, mnkData);
    mnkSolver MNK(mnkMode, mnkData);
    mnkData.clear();
    MNK.getMNKSetLine(mnkData);
    point2dtopt2dvec(mnkData, dPointsMNK);

    refreshChart();

    double a = MNK.getA();
    double b = MNK.getB();
    double c = MNK.getC();

    if (mnkMode == 0)
    {
        slapToLog("y(x) = a*x + b: a = " + QString::number(a) + "; b = " + QString::number(b));
    }
    if (mnkMode == 1)
    {
        slapToLog("y(x) = a*x + b: a = " + QString::number(a) + 
                "; b = " + QString::number(b) + 
                "; c = " + QString::number(c));
    }

    double pearson = 0;
    if (SR != nullptr)
    {
        SR->pearsonVsAvg(dPointsMNK, pearson);
    }
    slapToLog("Pearson coeff = " + QString::number(pearson));
}

void qtStatsWrangler::cbMNKSwitch()
{
    //unused
}