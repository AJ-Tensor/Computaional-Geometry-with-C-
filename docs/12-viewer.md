# 12. The viewer

[Contents](README.md) · Previous: [DCEL](11-dcel.md) · Next: [The tests](13-tests.md)

**Source:** `viewer/main.cpp`, `viewer/Viewer.h`, `viewer/Viewer.cpp`

The viewer opens a window and draws the faces of a DCEL. Each face gets its own colour.

![The viewer at the start](images/12-viewer-start.png)

Click the green button to show the triangles that fill each face:

![The viewer with triangles](images/12-viewer-triangles.png)

## What `main` does

1. Creates the 13 points of the sample polygon.
2. Builds a `DCEL_Polygon` from them.
3. Splits it between corners 1 and 3. That is why you see a red triangle and a blue rest.
4. Hands it to `Viewer` and calls `Run()`.

Errors, such as a missing font, arrive as exceptions. `main` prints them and returns 1.

## From geometry to pixels

![Geometry and screen coordinates](images/12-screen-coordinates.png)

In the geometry library the origin is in the middle and Y points up. On a screen the origin is the top left corner and Y points **down**. `ToScreen` converts, with 30 pixels per unit in a window of 1400 × 900:

```text
screen x = 700 + 30 * x
screen y = 450 - 30 * y          the minus sign turns Y around
```

So the corner (6, 8) appears at (700 + 180, 450 − 240) = (880, 210).

The window shows x from about −23.3 to 23.3 and y from −15 to 15. Anything outside is not visible.

## How a face is filled

SFML can only fill convex shapes, but a face may be concave. So `AddFace` triangulates each face and draws the triangles in one colour. The outline is drawn on top in black.

This is a good example of the parts working together: the DCEL supplies the faces, the triangulation makes them drawable, and SFML only ever sees triangles.

## The main loop

```cpp
while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
        HandleEvent(event);     // close the window, or click the button
    }
    Draw();                     // clear, draw everything, show it
}
```

Most window programs and games have this shape. `setFramerateLimit(60)` stops it from using a whole processor core.

All shapes are prepared once, in the constructor. `Draw` only displays them, from back to front: fills, triangle lines, outlines, labels, button.

## Things to try

1. Change the points in `main.cpp` to a shape of your own. Keep it simple, with no crossing edges.
2. Add a second split, for example between corners 5 and 8, and watch a third colour appear.
3. Draw the corner *numbers* instead of the coordinates. Look at `AddLabel`.
4. Make the button a different colour while the triangles are visible.

[Contents](README.md) · Previous: [DCEL](11-dcel.md) · Next: [The tests](13-tests.md)
