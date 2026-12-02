#include "gauss.h"

void gaussSolve(vMatrix eq, std::vector<double> &roots)
{
	//based on 
	// https://www.codewithc.com/c-program-for-gauss-elimination-method/?amp=1

	int i = 0, j = 0, k = 0;
	int n = eq.size();
	double sum = 0, c = 0;

	roots.resize(n);

	vMatrix inEq = eq;

	for (j = 1; j <= n; j++) /* loop for the generation of upper triangular matrix*/
	{
		for (i = 1; i <= n; i++)
		{
			if (i > j)
			{
				c = inEq[i-1][j - 1] / inEq[j - 1][j - 1];
				for (k = 1; k <= n + 1; k++)
				{
					std::cout << j << " - " << i << " - " << k << "\n";
					inEq[i - 1][k - 1] = inEq[i - 1][k - 1] - c * inEq[j - 1][k - 1];
					std::cout << "Done\n";
				}
			}
		}
	}

	//test print matrix
	for (int ii = 0; ii < inEq.size(); ii++)
	{
		for (int jj = 0; jj < inEq[ii].size(); jj++)
		{
			std::cout << inEq[ii][jj] << " ";
		}
		std::cout << "\n";
	}

	std::cout << "Upper triangle done\n";
	roots[n-1] = inEq[n-1][n + 1 - 1] / inEq[n-1][n-1];
	std::cout << "Primary root done (id  = " << n-1 << ")\n";
	std::cout << roots[n - 1] << "  = " << inEq[n - 1][n + 1 - 1] << " / " << inEq[n - 1][n - 1] <<"\n";

	/* this loop is for backward substitution*/
	for (i = n - 2; i >= 1 - 1; i--)
	{
		sum = 0;
		for (j = i + 1; j <= n-1; j++)
		{
			std::cout << i << " - " << j  << "\n";
			sum = sum + inEq[i][j] * roots[j];
			std::cout << "Done\n";
		}
		std::cout << "Calculating root[" << i << "]\n";
		roots[i] = (inEq[i][n + 1 - 1] - sum) / inEq[i][i];
		std::cout << "Done\n";
	}
	std::cout << "Roots found: "<< roots.size()<<"\n";
	for (int ii = 0; ii < roots.size(); ii++)
	{
		std::cout << ii << ") " << roots[ii] << "\n";
	}
}