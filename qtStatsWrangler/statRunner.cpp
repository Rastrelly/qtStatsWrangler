#include "statRunner.h"

statRunner::statRunner(const std::vector<pt2d>& source)
{
	dataSet = source;
}

void statRunner::makeAveragedDataSet()
{
	//1 make sorted dataset
	dataSetAvg.clear();

	if (dataSet.size() <= 1)
	{
		return;
	}

	std::vector<pt2d> dtsToSort = dataSet;
	std::vector<pt2d> dtsOutput = {};
	std::sort(dtsToSort.begin(), dtsToSort.end(),
		[](pt2d a, pt2d b) { return a.x < b.x; });

	//2 average duplicates
	int counter = 1;
	double sum = dtsToSort.front().y;
	double xPrev = dtsToSort.front().x;

	for (int i = 1; i <= dtsToSort.size(); ++i)
	{
		double cx = 0;
		if (i < dtsToSort.size()) cx = dtsToSort[i].x;
		else cx = xPrev;

		double cy = 0;
		if (i < dtsToSort.size()) cy = dtsToSort[i].y;
		else cy = dtsToSort[i-1].y;

		if (cx == xPrev)
		{
			counter++;
			sum += cy;
		}

		if (cx != xPrev || i == dtsToSort.size())
		{
			double cAvg = sum / counter;
			dtsOutput.push_back({xPrev,cAvg});
			xPrev = cx;
			sum = cy;
			counter = 1;
		}

	}

	//3 finalize
	dataSetAvg = dtsOutput;
}

void statRunner::getAveragedDataSet(std::vector<pt2d>& ads)
{
	ads = dataSetAvg;
}

void statRunner::calcYAvg()
{
	if (dataSet.size() < 1)
	{
		yAvg = 0;
		return;
	}

	double ySum = 0;
	for (const pt2d vl : dataSet)
	{
		ySum += vl.y;
	}
	yAvg = ySum / dataSet.size();
}

void statRunner::calcYSigma()
{
	if (dataSet.size() < 1)
	{
		ySigma = 0;
		return;
	}

	double sum = 0;
	for (const pt2d vl : dataSet)
	{
		sum += pow(abs(vl.y - yAvg), 2);
	}

	ySigma = sqrt(sum / dataSet.size());
}

void statRunner::calcUndefA_p()
{
	if (dataSet.size() < 1)
	{
		undefA = 0;
		return;
	}

	double sum = 0;
	for (const pt2d vl : dataSet)
	{
		sum += pow(abs(vl.y - yAvg),2);
	}

	undefA = sqrt(sum / (dataSet.size() * (dataSet.size()-1)));
}

void statRunner::calcUndefA()
{
	calcYAvg();
	calcYSigma();
	calcUndefA_p();
	makeAveragedDataSet();
	defineRangeHits(nr);
}

void statRunner::defineRangeHits(int rangesN)
{
	dataRangeHits.resize(rangesN);
	for (int i = 0; i < rangesN; ++i) dataRangeHits[i] = 0;

	if (dataSet.size() < 2) return;	

	double dataSetMin = dataSet.front().y;
	double dataSetMax = dataSet.front().y;

	for (int i = 1; i < dataSet.size(); ++i)
	{
		if (dataSet[i].y < dataSetMin) dataSetMin = dataSet[i].y;
		if (dataSet[i].y > dataSetMax) dataSetMax = dataSet[i].y;
	}

	double dataRangeWidth = (dataSetMax - dataSetMin) / rangesN;

	for (const pt2d& dv : dataSet)
	{
		for (int i = 0; i < rangesN; ++i)
		{
			if (dv.y >= dataSetMin + dataRangeWidth * i &&
				dv.y <= dataSetMin + dataRangeWidth * (i + 1))
			{
				dataRangeHits[i]++;
				break;
			}
		}
	}
}

void statRunner::getRangeHits(std::vector<int>& hits)
{
	if (dataRangeHits.size() > 0)
		hits = dataRangeHits;
	else
		return;
}

void statRunner::pearsonVsAvg(const std::vector<pt2d>& toPearson, double& coeff)
{
	int l = dataSetAvg.size() > toPearson.size() ? toPearson.size() : dataSetAvg.size();
	double avgDS = 0;
	double avgTP = 0;
	for (int i = 0; i < l; ++i)
	{
		avgDS += dataSetAvg[i].y;
		avgTP += toPearson[i].y;
	}
	avgDS /= (double)l;
	avgTP /= (double)l;
	double cov = 0;
	double sxsy2_1 = 0;
	double sxsy2_2 = 0;
	double sxsy = 0;
	for (int i = 0; i < l; ++i)
	{
		cov += (dataSetAvg[i].y - avgDS) * (toPearson[i].y - avgTP);
		sxsy2_1 = pow(dataSetAvg[i].y - avgDS,2);
		sxsy2_2 = pow(toPearson[i].y - avgTP, 2);
	}
	sxsy = sqrt(sxsy2_1 * sxsy2_2);
	coeff = cov / sxsy;
}