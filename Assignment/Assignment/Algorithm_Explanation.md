# Algorithm Explanation

## 1. Circle Rasterization

1. Create a 20 × 20 grid of equally spaced points.
2. Allow the user to draw a circle by dragging the mouse.
3. Record the circle center and calculate its radius using the distance between the center and mouse position.
4. Calculate the distance of each grid point from the circle center.
5. Calculate the absolute difference between the point distance and circle radius.
6. Highlight points whose difference is within the selected tolerance.
7. Draw the original circle in blue and inner and outer tolerance circles in red.

## 2. Best-Fit Circle

1. Create a 20 × 20 grid of points.
2. Allow the user to select or deselect points by clicking them.
3. Store the selected points in a vector.
4. Use the least-squares method to calculate the best-fit circle.
5. Convert the circle equation into a system of three linear equations.
6. Solve the equations using Gaussian elimination with partial pivoting.
7. Calculate the circle center and radius from the resulting coefficients.
8. Display the calculated circle in blue.

## 3. Mathematical Method

The general circle equation is:

(x - a)² + (y - b)² = r²

Where:
- a = X coordinate of the center
- b = Y coordinate of the center
- r = Radius of the circle

The expanded equation is:

x² + y² + Ax + By + C = 0

The center and radius are calculated using:

- a = -A / 2
- b = -B / 2
- r = √((A² + B²) / 4 - C)

## 4. User Controls

- Mouse drag: Draw a circle.
- Mouse click: Select or deselect grid points.
- G: Calculate the best-fit circle.
- C: Clear selected points and fitted circle.
- ESC: Exit the application.
