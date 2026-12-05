#pragma once

#include <cmath>
#include <vector>
#include <algorithm>

struct pt2d
{
	double x = 0, y = 0;
};

class statRunner
{
private:
	std::vector<pt2d> dataSet = {};
	std::vector<pt2d> dataSetAvg = {};
	std::vector<int> dataRangeHits = {};
	double yAvg = 0;
	double ySigma = 0;
	double undefA = 0;
	int nr = 5;

	void calcYAvg();
	void calcYSigma();
	void calcUndefA_p();
	void defineRangeHits(int rangesN);
	void makeAveragedDataSet();
public:
	statRunner(const std::vector<pt2d>& source);
	void calcUndefA();
	double getUndefA() { return undefA; }
	double getYSigma() { return ySigma; }
	void getRangeHits(std::vector<int>& hits);
	void getAveragedDataSet(std::vector<pt2d>& ads);
	void setNRanges(int val) { nr = val; }
	void pearsonVsAvg(const std::vector<pt2d>& toPearson, double& coeff);
};