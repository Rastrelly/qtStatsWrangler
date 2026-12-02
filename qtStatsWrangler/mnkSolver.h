#pragma once

#include <iostream>
#include <ctime>
#include <cmath>
#include "gauss.h"

struct point2d { double x, y; };

class mnkSolver
{

private:
	std::vector<point2d> ptsSet;
	std::vector<point2d> ptsSetMNK;
	std::vector<point2d> ptsSetMNKLine;

	int mnkMode = 0; //0 - lin, 1 - parab
	int maxErrVal = 200;
	bool useGauss = true;

	double a = 0, b = 0, c = 0;
	double ca = 0, cb = 0, cc = 0;

	void calcLinearMNKCoeffs(const std::vector<point2d>& dSet, double& a, double& b);
	void calcLinearMNKPts(const std::vector<point2d>& dSet, double a, double b, std::vector<point2d>& dSetMNK);
	void calcParabMNKCoeffs(const std::vector<point2d>& dSet, double& a, double& b, double& c);
	void calcParabMNKCoeffsMatrix(const std::vector<point2d>& dSet, double& a, double& b, double& c);
	void calcParabMNKPts(const std::vector<point2d>& dSet, double a, double b, double c, std::vector<point2d>& dSetMNK);

public:
	mnkSolver(int vmnkMode, const std::vector<point2d>& dSet);
	double getA() { return ca; }
	double getB() { return cb; }
	double getC() { return cc; }	
	void getMNKSetLine(std::vector<point2d> &mnkPts) { mnkPts = ptsSetMNK; }
};