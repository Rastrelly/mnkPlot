#include <iostream>
#include <ctime>
#include <cmath>
#include "glutPlotter.h"
#include "gauss.h"

std::vector<point2d> ptsSet;
std::vector<point2d> ptsSetMNK;
std::vector<point2d> ptsSetMNKLine;

int mnkMode = 1;
int maxErrVal = 200;

bool useGauss = true;

int main(int argc, char** argv)
{
	//1 make pts set

	srand(time(NULL));

	double xStart = -1 * (rand() % 101 + 10);
	double xEnd = rand() % 101 + 10;
	double xStep = rand() % 10 + 1;

	double a = rand() % 100 - 50;
	double b = rand() % 100 - 50;
	double c = rand() % 100 - 50;

	int n = ((xEnd - xStart) / xStep) + 1;

	for (int i = 0; i < n; i++)
	{
		double cx = xStart + xStep * i;
		double cy = mnkMode == 0 ? (a * cx + b) : (a * cx*cx + b * cx + c);
		ptsSetMNK.push_back({ cx, cy + rand()%maxErrVal - 0.5*maxErrVal });
		ptsSet.push_back({ cx, cy });
	}

	mnkSolver MNK;
	MNK.a = a;
	MNK.b = b;
	MNK.c = c;

	MNK.mnkMode = mnkMode;
	MNK.useGauss = useGauss;


	//2 calc coeffs for MNK
	switch (mnkMode)
	{
	default:
	case 0:
		MNK.calcLinearMNKCoeffs(ptsSetMNK, MNK.ca, MNK.cb);
		break;
	case 1:
		if (!MNK.useGauss)
		{
			MNK.calcParabMNKCoeffs(ptsSetMNK, MNK.ca, MNK.cb, MNK.cc);
		}
		else
		{
			MNK.calcParabMNKCoeffsMatrix(ptsSetMNK, MNK.ca, MNK.cb, MNK.cc);
			std::cout << "a = " << a << "\n";
			std::cout << "b = " << b << "\n";
			std::cout << "c = " << c << "\n";
		}
		break;
	}

	//3 calc MNK line
	switch (mnkMode)
	{
	default:
	case 0:
		MNK.calcLinearMNKPts(ptsSetMNK, MNK.ca, MNK.cb, ptsSetMNKLine);
		break;
	case 1:
		MNK.calcParabMNKPts(ptsSetMNK, MNK.ca, MNK.cb, MNK.cc, ptsSetMNKLine);
		break;
	}

	//4 render everything
	assignChart(ptsSet);
	assignMNKPoints(ptsSetMNK);
	assignMNKLine(ptsSetMNKLine);
	startGlutPlot(argc, argv, 800, 600);
}
