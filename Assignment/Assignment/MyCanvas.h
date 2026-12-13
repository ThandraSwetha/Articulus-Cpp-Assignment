
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(unsigned char key, int x, int y) override;

    void onMouseButton(int button, int state, int x, int y) override;

    void onMouseMotion(int x, int y) override;

private:
    // Task 1: Circle rasterization
    int centerX = 0;
    int centerY = 0;
    int mouseX = 0;
    int mouseY = 0;

    bool isDrawing = false;
    bool hasCircle = false;

    // Task 2: Selected grid points
    struct Point
    {
        double x;
        double y;
    };

    std::vector<Point> selectedPoints;

    // Best-fit circle result
    double fitCenterX = 0;
    double fitCenterY = 0;
    double fitRadius = 0;

    bool hasBestFitCircle = false;
};

#endif
