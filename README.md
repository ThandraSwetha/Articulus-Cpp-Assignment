# C++ Circle Rasterization and Best-Fit Circle

### Articulus – Software Engineer (C++) Assignment

**Candidate Name:** Thandra Swetha  
**Development Environment:** Windows 11  
**Visual Studio Version:** Visual Studio Community 2026  
**Platform Toolset:** v140 – Microsoft C++ Build Tools  
**Language:** C++  
**Graphics:** OpenGL + GLUT

---

## Project Overview

This project implements two mandatory problems using C++ and OpenGL.

**Problem 1 – Circle Rasterization:** Allows the user to draw a circle using the mouse and highlights grid points close to its circumference.

**Problem 2 – Best-Fit Circle:** Calculates a best-fit circle for user-selected points using the Algebraic Least-Squares method.

No additional third-party libraries are used apart from the OpenGL/GLUT framework provided with the starter code.

## Technologies Used

- C++
- OpenGL
- GLUT (`glut32.lib` / `glut32.dll`)
- Visual Studio Community 2026

## Dependencies

- `glut.h`
- `glut32.lib`
- `glut32.dll`
- Windows SDK
- MSVC C++ build tools

## How to Build and Run

1. Open `Assignment.sln` in Visual Studio.
2. Select the **Debug** configuration and **Win32** platform.
3. Select Build → Build Solution or press `Ctrl + Shift + B`.
4. Press `Ctrl + F5` to run the application without debugging.

## Problem 1 – Circle Rasterization

### Controls

| Action | Result |
| :--- | :--- |
| Mouse Down | Fixes the exact circle center |
| Mouse Drag | Updates the radius and displays the preview |
| Mouse Release | Finalizes the circle and rasterizes it |
| New Drag | Starts a new circle and resets the previous circle result |

### Display

- Initial Grid: 20 × 20 = 400 gray points
- Selected Points: Blue
- Original Circle: Thick blue
- Inner Circle: Thin red
- Outer Circle: Thin red

### Algorithm

1. **Grid:** Create a 20 × 20 grid with equally spaced points.
2. **Radius:** Calculate the radius using Euclidean distance:

   `r = sqrt((x2 - x1)^2 + (y2 - y1)^2)`

3. **Rasterization:** Calculate the distance `d` from the circle center to each grid point. Calculate radial error using:

   `e = |d - r|`

   Select a grid point when its radial error is less than or equal to the 5-pixel tolerance.

4. **Inner and Outer Circles:** Calculate the minimum and maximum distances from the original center among the selected points.

   `r_inner = min(d1, d2, ... dn)`

   `r_outer = max(d1, d2, ... dn)`

   Both circles use the original circle center. If no points are selected, the inner and outer circles are not drawn.

## Problem 2 – Best-Fit Circle

### Controls

| Key / Mouse | Result |
| :--- | :--- |
| Mouse Click | Selects or deselects a grid point |
| `G` | Calculates and displays the best-fit circle |
| `C` | Clears selected points and removes the fitted circle |
| `ESC` | Exits the application |

### Display

- Initial Grid: 20 × 20 = 400 gray points
- Selected Points: Blue
- Best-Fit Circle: Blue

### Algorithm – Algebraic Least Squares

The circle equation is:

`(x - a)^2 + (y - b)^2 = r^2`

After expansion:

`x^2 + y^2 + Ax + By + C = 0`

1. Calculate the required summations using the selected points.
2. Construct the 3 × 3 normal equation system.
3. Solve the equations using Gaussian Elimination with Partial Pivoting.
4. Calculate the circle center and radius:

   `a = -A / 2`

   `b = -B / 2`

   `r = sqrt((A^2 + B^2) / 4 - C)`

### Invalid Input Handling

- Insufficient points: Do not calculate a circle when there are fewer than three selected points.
- Singular or degenerate systems: Reject invalid solutions.
- Negative radius squared: Reject the result.
- Non-finite values: Reject invalid numerical results.


## Screenshots

### Initial Grid

![Initial Grid](Documentation/Screenshots/Initial_Grid.png)

### Problem 1 – Circle Rasterization

![Circle Rasterization](Documentation/Screenshots/Task1_Circle_Rasterization.png)

### Selected Points

![Selected Points](Documentation/Screenshots/Selected_Points.png)

### Problem 2 – Best-Fit Circle

![Best-Fit Circle](Documentation/Screenshots/Task2_Best_Fit_Circle.png)


## Testing Report

| Test | Expected Result | Verification |
| :--- | :--- | :--- |
| Application Startup | 400 gray grid points | Passed |
| Circle Drag | Preview circle updates | Passed |
| Circle Rasterization | Blue selected points and blue/red circles | Passed |
| New Circle | Previous circle result is reset | Passed |
| Point Selection | Click toggles point selection | Passed |
| Press G | Blue best-fit circle appears | Passed |
| Press C | Selected points and fitted circle are cleared | Passed |
| Edge Cases | Zero radius, boundary circles and invalid point sets | Pending further verification |

## Folder Structure

```text
Articulus_Cpp_Assignment/
│
├── README.md
│
├── Assignment/
│   ├── Assignment.sln
│   └── Assignment/
│       ├── Assignment.vcxproj
│       ├── Assignment.vcxproj.filters
│       ├── main.cpp
│       ├── Canvas.cpp
│       ├── Canvas.h
│       ├── MyCanvas.cpp
│       ├── MyCanvas.h
│       ├── glut.h
│       ├── glut32.dll
│       └── glut32.lib
│
└── Documentation/
    ├── Algorithm_Explanation.md
    ├── Test_Report.md
    └── Screenshots/
        ├── Initial_Grid.png
        ├── Task1_Circle_Rasterization.png
        ├── Selected_Points.png
        └── Task2_Best_Fit_Circle.png
```
