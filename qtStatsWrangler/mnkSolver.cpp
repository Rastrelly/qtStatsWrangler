#include "mnkSolver.h"


mnkSolver::mnkSolver(int vmnkMode, const std::vector<point2d>& dSet)
{
	mnkMode = vmnkMode;
	ptsSet = dSet;
	ptsSetMNK.clear();

	switch (mnkMode)
	{
	default:
	case 0:
		calcLinearMNKCoeffs(ptsSet, ca, cb);
		break;
	case 1:
		if (!useGauss)
		{
			calcParabMNKCoeffs(ptsSet, ca, cb, cc);
		}
		else
		{
			calcParabMNKCoeffsMatrix(ptsSet, ca, cb, cc);
		}
		break;
	}

	//3 calc MNK line
	switch (mnkMode)
	{
	default:
	case 0:
		calcLinearMNKPts(ptsSet, ca, cb, ptsSetMNK);
		break;
	case 1:
		calcParabMNKPts(ptsSet, ca, cb, cc, ptsSetMNK);
		break;
	}
}


void mnkSolver::calcLinearMNKCoeffs(const std::vector<point2d>& dSet, double& a, double& b)
{
	//y = ax + b
	int n = dSet.size();
	double sx = 0;
	double sy = 0;
	double sxy = 0;
	double sx2 = 0;

	//get sums
	for (int i = 0; i < n; i++)
	{
		sx += dSet[i].x;
		sy += dSet[i].y;
		sxy += (dSet[i].x * dSet[i].y);
		sx2 += pow(dSet[i].x, 2);
	}

	a = (n * sxy - (sx * sy)) / (n * sx2 - (sx * sx));
	b = (sy * sx2 - (sx * sxy)) / (n * sx2 - (sx * sx));
	
	
	
	//a = (sx2 * sy - sxy * sx) / (pow(sx, 2) - n * sx2);
	//b = (sy*sx2-sx*sxy)/ (pow(sx, 2) - n * sx2);
		//(n * sxy - sx * sy) / (n * sx2 - n * pow(sx, 2));
	
}

void mnkSolver::calcLinearMNKPts(const std::vector<point2d>& dSet, double a, double b, std::vector<point2d>& dSetMNK)
{
	dSetMNK.clear();
	double x1 = dSet[0].x;
	double x2 = dSet[dSet.size() - 1].x;
	double step = (x2 - x1) / 100;
	double cx = x1;
	while (cx <= x2)
	{
		dSetMNK.push_back({ cx,a * cx + b });
		cx += step;
	}
}

void mnkSolver::calcParabMNKCoeffs(const std::vector<point2d>& dSet, double& a, double& b, double& c)
{
	//y = ax^2 + bx + c
	int n = dSet.size();
	double sx = 0;
	double sy = 0;
	double sxy = 0;
	double sx2 = 0;
	double sx3 = 0;
	double sx2y = 0;
	double sx4 = 0;

	//get sums
	for (int i = 0; i < n; i++)
	{
		sx += dSet[i].x;
		sy += dSet[i].y;
		sxy += (dSet[i].x * dSet[i].y);
		sx2 += pow(dSet[i].x, 2);
		sx3 += pow(dSet[i].x, 3);
		sx2y += (pow(dSet[i].x, 2) * dSet[i].y);
		sx4 += pow(dSet[i].x, 4);
	}

	a = (sy * pow(sx2, 2) - sxy * sx2 * sx - n * sx2y * sx2 + sx2y * pow(sx, 2) - sx3 * sy * sx + n * sx3 * sxy) /
		(pow(sx2, 3) - 2 * sx2 * sx3 * sx - n * sx4 * sx2 + n * pow(sx3, 2) + sx4 * pow(sx, 2));
	b = (pow(sx2, 2) * sxy - sx2 * sx3 * sy + n * sx3 * sx2y + sx4 * sx * sy - n * sx4 * sxy - sx2 * sx * sx2y) /
		(pow(sx2, 3) - 2 * sx2 * sx3 * sx - n * sx4 * sx2 + n * pow(sx3, 2) + sx4 * pow(sx, 2));
	c = (sx2y * pow(sx2, 2) - sxy * sx2 * sx3 - sx4 * sy * sx2 + sy * pow(sx3, 2) - sx * sx2y * sx3 + sx4 * sxy * sx) /
		(pow(sx2, 3) - 2 * sx2 * sx3 * sx - n * sx4 * sx2 + n * pow(sx3, 2) + sx4 * pow(sx, 2));
}


void mnkSolver::calcParabMNKCoeffsMatrix(const std::vector<point2d>& dSet, double& a, double& b, double& c)
{

	//y = ax^2 + bx + c
	int n = dSet.size();
	double sx = 0;
	double sy = 0;
	double sxy = 0;
	double sx2 = 0;
	double sx3 = 0;
	double sx4 = 0;
	double sx2y = 0;

	//get sums
	for (int i = 0; i < n; i++)
	{
		sx += dSet[i].x;
		sy += dSet[i].y;
		sxy += (dSet[i].x * dSet[i].y);
		sx2 += pow(dSet[i].x, 2);
		sx3 += pow(dSet[i].x, 3);
		sx4 += pow(dSet[i].x, 4);
		sx2y += (pow(dSet[i].x, 2) * dSet[i].y);
	}

	//alternatively, make a matrix setup from the source data

	/*

	a * (2 * sx4) + b * (2 * sx3) + c * (2 * sx2) = 2 * sx2y
	a * (2 * sx3) + b * (2 * sx2) + c * (2 * sx) = 2 * sxy
	a * (2 * sx2) + b * (2 * sx) + c * (2 * n) = 2 * sy

	*/

	//make equation matrix
	vMatrix sysEq =
	{
		{2 * sx4, 2 * sx3, 2 * sx2, 2 * sx2y},
		{2 * sx3, 2 * sx2, 2 * sx, 2 * sxy},
		{2 * sx2, 2 * sx, static_cast<double>(2 * n), 2 * sy}
	};

	std::vector<double> roots = {};

	gaussSolve(sysEq, roots);

	if (roots.size() >= 3)
	{
		a = roots[0];
		b = roots[1];
		c = roots[2];
	}
}


void mnkSolver::calcParabMNKPts(const std::vector<point2d>& dSet, double a, double b, double c, std::vector<point2d>& dSetMNK)
{
	dSetMNK.clear();
	double x1 = dSet[0].x;
	double x2 = dSet[dSet.size() - 1].x;
	double step = (x2 - x1) / 100;
	double cx = x1;
	while (cx <= x2)
	{
		dSetMNK.push_back({ cx,a * pow(cx,2) + b * cx + c });
		cx += step;
	}
}