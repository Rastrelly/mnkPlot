#include "glutPlotter.h"

std::vector<point2d> globChart = {};
std::vector<point2d> mnkPoints = {};
std::vector<point2d> mnkLine = {};

double ySclMult = 1.0f;

void assignChart(std::vector<point2d> chrt)
{
	globChart = chrt;
}

void assignMNKPoints(std::vector<point2d> pts)
{
	mnkPoints = pts;
}

void assignMNKLine(std::vector<point2d> pts)
{
	mnkLine = pts;
}

void setupChartSpace()
{
	if (globChart.size() > 1)
	{
		double xmin = globChart[0].x;
		double xmax = globChart[globChart.size() - 1].x;
		double ymin = globChart[0].y;
		double ymax = globChart[0].y;
		for (int i = 1; i < globChart.size(); i++)
		{
			if (globChart[i].y > ymax) ymax = globChart[i].y;
			if (globChart[i].y < ymin) ymin = globChart[i].y;
		}

		ySclMult = (ymax - ymin) / (xmax - xmin);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluOrtho2D(xmin,xmax,ymin,ymax);

	}
}

void drawPoint2D(point2d pt, double r, float clr[3], int sides)
{
	glColor3fv(clr);

	double angStep = 360.0f / sides;

	glVertex2d(pt.x, pt.y);

	glBegin(GL_TRIANGLE_FAN);
	for (int i = 0; i < sides; i++)
	{
		double cAng = angStep * i;
		double cx = pt.x + r*sin(cAng * 3.140f / 180.0f);
		double cy = pt.y + r*cos(cAng * 3.140f / 180.0f)*ySclMult;
		glVertex2d(cx, cy);
	}
	glEnd();
}


void drawChartLine(std::vector<point2d> vec, float clr[3], int width)
{
	glColor3fv(clr);
	glLineWidth(width);

	glBegin(GL_LINE_STRIP);
	for (point2d pt : vec)
	{
		glVertex2d(pt.x, pt.y);
	}
	glEnd();
}


void displayChart()
{
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	float clrLine[3] = { 0.0f,1.0f,0.0f };
	float clrMNK[3] = { 0.0f,0.0f,1.0f };
	float clrPoin[3] = { 1.0f,0.0f,0.0f };
	drawChartLine(globChart, clrLine, 2);
	drawChartLine(mnkLine, clrMNK, 2);
	for (point2d mnkpt : mnkPoints)
	{
		drawPoint2D(mnkpt, 1, clrPoin, 16);
	}
}


void drawPlot()
{
	glClear(GL_COLOR_BUFFER_BIT);

	setupChartSpace();
	displayChart();

	glutSwapBuffers();	
}

void reshapePlot(int w, int h)
{
	glViewport(0, 0, w, h);
}


void startGlutPlot(int argc, char** argv, int winW, int winH)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(winW, winH);
	glutCreateWindow("Plot");
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
	glutReshapeFunc(reshapePlot);
	glutDisplayFunc(drawPlot);
	glutMainLoop();
}
