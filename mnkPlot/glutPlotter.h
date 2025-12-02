#pragma once
#include <vector>
#include <GL/freeglut.h>

struct point2d { double x, y; };

void assignChart(std::vector<point2d> chrt);
void assignMNKPoints(std::vector<point2d> pts);
void assignMNKLine(std::vector<point2d> pts);
void setupChartSpace();
void drawPlot();
void reshapePlot(int w, int h);
void startGlutPlot(int argc, char** argv, int winW, int winH);
