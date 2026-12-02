#pragma once
#include <vector>
#include "mnkSolver.h"
#include <GL/freeglut.h>

void assignChart(std::vector<point2d> chrt);
void assignMNKPoints(std::vector<point2d> pts);
void assignMNKLine(std::vector<point2d> pts);
void setupChartSpace();
void drawPlot();
void reshapePlot(int w, int h);
void startGlutPlot(int argc, char** argv, int winW, int winH);
