# C++ Circle Rasterization and Best-Fit Circle
### Articulus - Software Engineer (C++) Assignment

**Candidate Name:** [Nee Peru Ikkada Rayi]
**Development Environment:** Windows 10 / 11
**Visual Studio Version:** [Ex: Visual Studio 2022]
**Language:** C++
**Graphics:** OpenGL + GLUT

---

## Project Overview
This project implements two mandatory problems using C++ and OpenGL.

**Problem 1 - Circle Rasterization:** User mouse tho circle draw chesthe, aa circle ki daggara unna grid points ni highlight chesthundi.
**Problem 2 - Best-Fit Circle:** User select chesina points ki best-fit ayye circle ni Least-Squares method tho calculate chesthundi.

No third-party libraries are used except OpenGL / GLUT as provided in starter code.

## Technologies Used
- C++
- OpenGL
- GLUT (glut32.lib / glut32.dll)
- Visual Studio

## Dependencies
- `glut.h`
- `glut32.lib`
- `glut32.dll` (exe pakkana undali)
- Windows SDK

## How to Build & Run
1. Open `Assignment.sln` in Visual Studio.
2. Select `Debug` and `Win32` (x86) - x64 vaddu, GLUT Win32 ye.
3. Build -> Build Solution (Ctrl + Shift + B)
4. Press `Ctrl + F5` to run without debugging.

## Problem 1 - Circle Rasterization - Controls

| Action | Result |
| :--- | :--- |
| Mouse Down | Circle center fix avthundi |
| Mouse Drag | Radius update avthundi, preview circle kanipisthundi |
| Mouse Release | Rasterization start avthundi |
| New Drag | Old circle reset avthundi, kottha circle start avthundi |

**Display:**
- Initial Grid: 20 x 20 = 400 Gray points
- Selected Points: Green
- Original Circle: Thick Blue
- Inner Circle: Thin Red
- Outer Circle: Thin Red

### Problem 1 Algorithm
1. **Grid:** 20 x 20 grid, equal spacing, centered.
2. **Radius:** Euclidean distance formula:
   `r = sqrt((x2 - x1)^2 + (y2 - y1)^2)`
3. **Rasterization:** Prathi grid point ki center nunchi distance `d` calculate chesi, radial error `e = |d - r|` chustham. `e` grid spacing lo sagam kante thakkuva unte aa point ni select chestham.
4. **Inner / Outer:**
   `r_inner = min(d1, d2, ... dn)` - Selected points lo minimum distance
   `r_outer = max(d1, d2, ... dn)` - Selected points lo maximum distance
   Rendu original center ne use chesthay.

## Problem 2 - Best-Fit Circle - Controls

| Key / Mouse | Result |
| :--- | :--- |
| Mouse Click | Point select / deselect (toggle) |
| `G` | Best-fit circle calculate chesi chupisthundi |
| `C` | Anni points clear, circle remove |
| `ESC` | Exit |

**Display:**
- Initial Grid: 20 x 20 = 400 Gray points
- Selected Points: Orange
- Best-Fit Circle: Blue

### Problem 2 Algorithm - Algebraic Least-Squares
Circle equation: `(x - a)^2 + (y - b)^2 = r^2`
Expand cheste: `x^2 + y^2 + A*x + B*y + C = 0`

1. Selected points nunchi summations calculate chestham.
2. 3x3 Normal Equation system construct chestham.
3. Gaussian Elimination with Partial Pivoting tho solve chestham.
4. Center and Radius:
   `a = -A / 2`
   `b = -B / 2`
   `r = sqrt((A^2 + B^2) / 4 - C)`

### Invalid Input Handling
- 0, 1, 2 points unte: Circle veyyamu, insufficient points.
- 3 Collinear points unte: Invalid fit, reject chestham.
- Radius squared negative / NaN vasthe: Reject chestham.



## Screenshots

### Initial Grid
![Initial Grid](Initial_Grid.png)

### Problem 1 - Circle Rasterization
![Circle Rasterization](Task1_Circle_Rasterization.png)

### Selected Points
![Selected Points](Selected_Points.png)

### Problem 2 - Best-Fit Circle
![Best Fit Circle](Task2_Best_Fit_Circle.png)

## Testing Report

| Test | Expected | Actual | Status |
| :--- | :--- | :--- | :--- |
| App Startup | 400 Gray points | 400 Gray points | Pass |
| Circle Drag | Preview updates | Preview updates | Pass |
| Rasterization | Green points + Blue/Red circles | Same as expected | Pass |
| Problem 1 Reset | New drag clears old | Clears old | Pass |
| Point Selection | Click toggles Orange/Gray | Toggles | Pass |
| Press G | Best-fit Blue circle | Blue circle shown | Pass |
| Press C | Grid clears | Grid clears | Pass |
| Invalid Input | No crash | No crash | Pass |


## Folder Structure


Circle_Assignment_Submission/
└── Assignment/
    │
    ├── Assignment.sln
    │
    ├── Assignment/
    │   ├── Assignment.vcxproj
    │   ├── Assignment.vcxproj.filters
    │   ├── main.cpp
    │   ├── Canvas.cpp
    │   ├── Canvas.h
    │   ├── MyCanvas.cpp
    │   ├── MyCanvas.h
    │   ├── glut.h
    │   │
    │   ├── README.md
    │   ├── Algorithm_Explanation.md
    │   ├── Test_Report.md
    │   │
    │   ├── Initial_Grid.png
    │   ├── Task1_Circle_Rasterization.png
    │   ├── Selected_Points.png
    │   └── Task2_Best_Fit_Circle.png
    │
    └── Debug/
