
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    const int gridSize = 20;
    const int spacing = 18;
    const double tolerance = 5.0;

    const int startX = (_width - (gridSize - 1) * spacing) / 2;
    const int startY = (_height - (gridSize - 1) * spacing) / 2;

    double radius = 0.0;

    if (isDrawing || hasCircle)
    {
        double dx = mouseX - centerX;
        double dy = mouseY - centerY;
        radius = std::sqrt(dx * dx + dy * dy);
    }

    double minDistance = 0.0;
    double maxDistance = 0.0;
    bool foundRasterPoint = false;

    // Draw grid points
    for (int row = 0; row < gridSize; row++)
    {
        for (int col = 0; col < gridSize; col++)
        {
            int x = startX + col * spacing;
            int y = startY + row * spacing;

            bool selectedForFit = false;

            for (const Point& p : selectedPoints)
            {
                if (std::fabs(p.x - x) < 1 &&
                    std::fabs(p.y - y) < 1)
                {
                    selectedForFit = true;
                    break;
                }
            }

            bool selectedForRaster = false;
            double distance = 0.0;

            if (hasCircle && radius > 0.0)
            {
                double dx = x - centerX;
                double dy = y - centerY;
                distance = std::sqrt(dx * dx + dy * dy);

                if (std::fabs(distance - radius) <= tolerance)
                {
                    selectedForRaster = true;

                    if (!foundRasterPoint)
                    {
                        minDistance = distance;
                        maxDistance = distance;
                        foundRasterPoint = true;
                    }
                    else
                    {
                        minDistance = std::min(minDistance, distance);
                        maxDistance = std::max(maxDistance, distance);
                    }
                }
            }

            if (selectedForFit || selectedForRaster)
            {
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                drawPoint(x, y, 100, 100, 100);
            }
        }
    }

    // Task 1: Original circle
    if (isDrawing || hasCircle)
    {
        glLineWidth(3.0f);

        drawCircle(
            centerX,
            centerY,
            static_cast<GLuint>(std::round(radius)),
            0, 0, 255
        );

        glLineWidth(1.0f);

        // Inner and outer circles after rasterization
        if (hasCircle && foundRasterPoint)
        {
            drawCircle(
                centerX,
                centerY,
                static_cast<GLuint>(std::round(minDistance)),
                255, 0, 0
            );

            drawCircle(
                centerX,
                centerY,
                static_cast<GLuint>(std::round(maxDistance)),
                255, 0, 0
            );
        }

        glLineWidth(1.3f);
    }

    // Task 2: Best-fit circle
    if (hasBestFitCircle)
    {
        glLineWidth(2.0f);

        drawCircle(
            static_cast<int>(std::round(fitCenterX)),
            static_cast<int>(std::round(fitCenterY)),
            static_cast<GLuint>(std::round(fitRadius)),
            0, 0, 255
        );

        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            centerX = x;
            centerY = y;

            mouseX = x;
            mouseY = y;

            isDrawing = true;
            hasCircle = false;
        }
        else if (state == GLUT_UP)
        {
            mouseX = x;
            mouseY = y;

            int dx = x - centerX;
            int dy = y - centerY;

            // Click: select or deselect a grid point
            if (dx * dx + dy * dy <= 9)
            {
                const int gridSize = 20;
                const int spacing = 18;

                const int startX = (_width - (gridSize - 1) * spacing) / 2;
                const int startY = (_height - (gridSize - 1) * spacing) / 2;

                int col = static_cast<int>(
                    std::round((x - startX) / static_cast<double>(spacing))
                    );

                int row = static_cast<int>(
                    std::round((y - startY) / static_cast<double>(spacing))
                    );

                if (row >= 0 && row < gridSize &&
                    col >= 0 && col < gridSize)
                {
                    int gridX = startX + col * spacing;
                    int gridY = startY + row * spacing;

                    double distance = std::sqrt(
                        (x - gridX) * (x - gridX) +
                        (y - gridY) * (y - gridY)
                    );

                    if (distance <= 9.0)
                    {
                        bool found = false;

                        for (size_t i = 0; i < selectedPoints.size(); i++)
                        {
                            if (selectedPoints[i].x == gridX &&
                                selectedPoints[i].y == gridY)
                            {
                                selectedPoints.erase(
                                    selectedPoints.begin() + i
                                );
                                found = true;
                                break;
                            }
                        }

                        if (!found)
                        {
                            selectedPoints.push_back({
                                static_cast<double>(gridX),
                                static_cast<double>(gridY)
                                });
                        }

                        hasBestFitCircle = false;
                    }
                }

                isDrawing = false;
                hasCircle = false;
            }
            else
            {
                // Drag: start a new rasterization result
                selectedPoints.clear();
                hasBestFitCircle = false;

                isDrawing = false;
                hasCircle = true;
            }
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDrawing)
    {
        mouseX = x;
        mouseY = y;
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }

    // C: Clear selected points and fitted circle
    if (key == 'c' || key == 'C')
    {
        selectedPoints.clear();
        hasBestFitCircle = false;

        refresh();
        return;
    }

    // G: Calculate best-fit circle
    if (key == 'g' || key == 'G')
    {
        if (selectedPoints.size() < 3)
        {
            std::cout << "Select at least 3 points." << std::endl;
            return;
        }

        // Normal equations:
        // x*x + y*y + A*x + B*y + C = 0

        double matrix[3][4] = { 0 };

        for (const Point& p : selectedPoints)
        {
            double xVal = p.x;
            double yVal = p.y;
            double z = -(xVal * xVal + yVal * yVal);

            matrix[0][0] += xVal * xVal;
            matrix[0][1] += xVal * yVal;
            matrix[0][2] += xVal;
            matrix[0][3] += xVal * z;

            matrix[1][0] += xVal * yVal;
            matrix[1][1] += yVal * yVal;
            matrix[1][2] += yVal;
            matrix[1][3] += yVal * z;

            matrix[2][0] += xVal;
            matrix[2][1] += yVal;
            matrix[2][2] += 1;
            matrix[2][3] += z;
        }

        // Gaussian elimination with partial pivoting
        bool valid = true;

        for (int i = 0; i < 3; i++)
        {
            int pivot = i;

            for (int j = i + 1; j < 3; j++)
            {
                if (std::fabs(matrix[j][i]) >
                    std::fabs(matrix[pivot][i]))
                {
                    pivot = j;
                }
            }

            if (std::fabs(matrix[pivot][i]) < 1e-10)
            {
                valid = false;
                break;
            }

            for (int k = 0; k < 4; k++)
            {
                std::swap(matrix[i][k], matrix[pivot][k]);
            }

            double divisor = matrix[i][i];

            for (int k = i; k < 4; k++)
            {
                matrix[i][k] /= divisor;
            }

            for (int j = 0; j < 3; j++)
            {
                if (j != i)
                {
                    double factor = matrix[j][i];

                    for (int k = i; k < 4; k++)
                    {
                        matrix[j][k] -= factor * matrix[i][k];
                    }
                }
            }
        }

        if (!valid)
        {
            std::cout << "Cannot fit a circle. Select better points."
                << std::endl;
            hasBestFitCircle = false;
            refresh();
            return;
        }

        double A = matrix[0][3];
        double B = matrix[1][3];
        double C = matrix[2][3];

        double a = -A / 2.0;
        double b = -B / 2.0;

        double radiusSquared =
            (A * A + B * B) / 4.0 - C;

        if (radiusSquared <= 0 ||
            !std::isfinite(radiusSquared) ||
            !std::isfinite(a) ||
            !std::isfinite(b))
        {
            std::cout << "Invalid circle. Select better points."
                << std::endl;
            hasBestFitCircle = false;
            refresh();
            return;
        }

        fitCenterX = a;
        fitCenterY = b;
        fitRadius = std::sqrt(radiusSquared);

        hasBestFitCircle = true;

        std::cout << "Best-fit circle calculated!" << std::endl;
        std::cout << "Center: (" << fitCenterX
            << ", " << fitCenterY << ")" << std::endl;
        std::cout << "Radius: " << fitRadius << std::endl;
    }

    refresh();
}
