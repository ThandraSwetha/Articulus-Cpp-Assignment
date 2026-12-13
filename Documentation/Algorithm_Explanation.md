# Algorithm Explanation

## 1. Circle Rasterization

1. Create a 20 × 20 grid containing 400 equally spaced points with 18-pixel spacing.
2. When the user presses the left mouse button, record the exact mouse position as the circle center.
3. While dragging the mouse, calculate the circle radius using Euclidean distance between the center and current mouse position.
4. On mouse release, finalize the radius and calculate the distance of every grid point from the circle center.
5. Calculate the radial error using the absolute difference between the grid-point distance and the circle radius.
6. Select grid points whose radial error is less than or equal to the 5-pixel tolerance. Highlight these points in blue.
7. Draw the original circle as a thick blue circle.
8. Find the minimum and maximum distances among the selected grid points.
9. Draw the inner and outer circles in thin red using these minimum and maximum distances as their radii, with the original center.
10. If no grid points are selected, do not draw the inner and outer circles.
11. When a new circle is drawn, reset the previous rasterization result.

## 2. Best-Fit Circle

1. Create a 20 × 20 grid of points.
2. Allow the user to select or deselect grid points by clicking them.
3. Store the selected points in a vector and highlight them in blue.
4. When the user presses G, calculate the best-fit circle using the Algebraic Least-Squares method.
5. Expand the standard circle equation into a linear equation with three unknown coefficients.
6. Construct the 3 × 3 normal equation system using the selected points.
7. Solve the equations using Gaussian Elimination with Partial Pivoting.
8. Calculate the circle center and radius from the resulting coefficients.
9. Display the calculated best-fit circle in blue.

## 3. Mathematical Method

The standard circle equation is:

(x - a)² + (y - b)² = r²

Where:
- a = X coordinate of the circle center
- b = Y coordinate of the circle center
- r = Radius of the circle

After expansion:

x² + y² + Ax + By + C = 0

The center and radius are calculated using:

- a = -A / 2
- b = -B / 2
- r = √((A² + B²) / 4 - C)

## 4. Invalid Input Handling

- Fewer than three selected points: Do not calculate a circle.
- Singular or degenerate equation systems: Reject the solution.
- Non-positive or invalid radius squared: Reject the result.
- Non-finite numerical values: Reject the result.

## 5. User Controls

| Action | Function |
|---|---|
| Mouse drag | Draw a circle |
| Mouse click | Select or deselect a grid point |
| G | Calculate the best-fit circle |
| C | Clear selected points and fitted circle |
| ESC | Exit the application |

## 6. Technologies

- Programming Language: C++
- Graphics: OpenGL and GLUT
- Development Environment: Visual Studio Community 2026
- Platform: Windows 11