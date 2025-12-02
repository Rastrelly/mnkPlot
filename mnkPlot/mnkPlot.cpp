#include <iostream>
#include <ctime>
#include <cmath>
#include "glutPlotter.h"
#include "gauss.h"

std::vector<point2d> ptsSet;
std::vector<point2d> ptsSetMNK;
std::vector<point2d> ptsSetMNKLine;

//global settings
int mnkMode = 1; //0 - lin, 1 - parab
int maxErrVal = 9001;
bool useGauss = true;

double a = 0, b = 0, c = 0;
double ca = 0, cb = 0, cc = 0;

void calcLinearMNKCoeffs(const std::vector<point2d> &dSet, double &a, double &b)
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

	a = (sx*sy - n * sxy) / (pow(sx, 2) - n * sx2);
	b = (sx2*sy - sxy * sx) / (pow(sx, 2) - n * sx2);
}

void calcLinearMNKPts(const std::vector<point2d> &dSet, double a, double b, std::vector<point2d> &dSetMNK)
{
	dSetMNK.clear();
	double x1 = dSet[0].x;
	double x2 = dSet[dSet.size() - 1].x;
	double step = (x2 - x1) / 100;
	double cx = x1;
	while (cx <= x2)
	{
		dSetMNK.push_back({ cx,a*cx + b });
		cx += step;
	}
}

void calcParabMNKCoeffs(const std::vector<point2d> &dSet, double &a, double &b, double &c)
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

	a = (sy*pow(sx2, 2) - sxy * sx2*sx - n * sx2y*sx2 + sx2y * pow(sx, 2) - sx3 * sy*sx + n * sx3*sxy) /
		(pow(sx2,3)-2*sx2*sx3*sx-n*sx4*sx2+n*pow(sx3,2)+sx4*pow(sx,2));
	b = (pow(sx2, 2)*sxy - sx2 * sx3*sy + n * sx3*sx2y + sx4 * sx*sy - n * sx4*sxy - sx2 * sx*sx2y) /
		(pow(sx2,3)-2*sx2*sx3*sx-n*sx4*sx2+n*pow(sx3,2)+sx4*pow(sx,2));
	c = (sx2y*pow(sx2, 2) - sxy * sx2*sx3 - sx4 * sy*sx2 + sy * pow(sx3, 2) - sx * sx2y*sx3 + sx4 * sxy*sx) /
		(pow(sx2,3)-2*sx2*sx3*sx-n*sx4*sx2+n*pow(sx3,2)+sx4*pow(sx,2));
}


void calcParabMNKCoeffsMatrix(const std::vector<point2d> &dSet, double &a, double &b, double &c)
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


void calcParabMNKPts(const std::vector<point2d> &dSet, double a, double b, double c, std::vector<point2d> &dSetMNK)
{
	dSetMNK.clear();
	double x1 = dSet[0].x;
	double x2 = dSet[dSet.size() - 1].x;
	double step = (x2 - x1) / 100;
	double cx = x1;
	while (cx <= x2)
	{
		dSetMNK.push_back({ cx,a*pow(cx,2) + b*cx + c });
		cx += step;
	}
}


int main(int argc, char** argv)
{
	//1 make pts set

	srand(time(NULL));

	double xStart = -1 * (rand() % 101 + 10);
	double xEnd = rand() % 101 + 10;
	double xStep = rand() % 10 + 1;

	a = rand() % 100 - 50;
	b = rand() % 100 - 50;
	c = rand() % 100 - 50;

	int n = ((xEnd - xStart) / xStep) + 1;

	for (int i = 0; i < n; i++)
	{
		double cx = xStart + xStep * i;
		double cy = mnkMode == 0 ? (a * cx + b) : (a * cx*cx + b * cx + c);
		ptsSetMNK.push_back({ cx, cy + rand()%maxErrVal - 0.5*maxErrVal });
		ptsSet.push_back({ cx, cy });
	}


	//2 calc coeffs for MNK
	switch (mnkMode)
	{
	default:
	case 0:
		calcLinearMNKCoeffs(ptsSetMNK, ca, cb);
		break;
	case 1:
		if (!useGauss)
		{
			calcParabMNKCoeffs(ptsSetMNK, ca, cb, cc);			
		}
		else
		{
			calcParabMNKCoeffsMatrix(ptsSetMNK, ca, cb, cc);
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
		calcLinearMNKPts(ptsSetMNK, ca, cb, ptsSetMNKLine);
		break;
	case 1:
		calcParabMNKPts(ptsSetMNK, ca, cb, cc, ptsSetMNKLine);
		break;
	}

	//4 render everything
	assignChart(ptsSet);
	assignMNKPoints(ptsSetMNK);
	assignMNKLine(ptsSetMNKLine);
	startGlutPlot(argc, argv, 800, 600);
}
