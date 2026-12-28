# 12. The viewer

[Contents](README.md) · Previous: [DCEL](11-dcel.md) · Next: [The tests](13-tests.md)

**Source:** `viewer/` (`main`, `Viewer`, `Scene.h`, `Scenes.cpp`, `Canvas`)

The viewer lets you play with the algorithms. It has eight pages. Several of them use later chapters, so come back here as you go on.

![The viewer at the start](images/12-viewer-start.png)

*Page 1: the sample polygon as a DCEL, split into two faces.*

## Using it

| Key or mouse | Does |
|---|---|
| `Left` / `Right`, or `1` to `8` | change page |
| click | add a point, a corner or a segment, depending on the page |
| `R` | new random data (page 2: the sample polygon) |
| `C` | clear |
| green button | an extra for this page, such as "Show triangles" |

| Page | Shows | Try this | Chapter |
|---|---|---|---|
| 1 | DCEL and triangulation | press the button | [10](10-triangulation.md), [11](11-dcel.md) |
| 2 | Monotone pieces and guards | press `C` and draw your own polygon | [15](15-polygon-partition.md) |
| 3 | Segment intersection | click twice to add a segment | [14](14-segment-intersection.md) |
| 4 | Convex hull | click outside the hull, then inside | [16](16-convex-hulls.md) |
| 5 | Convex hull in 3D | watch it turn | [16](16-convex-hulls.md) |
| 6 | KD-tree and nearest point | move the mouse | [18](18-range-queries.md) |
| 7 | Quad tree | press "Balance" | [19](19-quad-trees.md) |
| 8 | Shortest path | move the mouse, then click to move the start | [20](20-graphs.md) |

![Pages 2 to 8](images/12-viewer-pages.png)

*Page 2 twice (sample polygon and one drawn by hand), then pages 3 to 8.*

On page 2, the outline turns red when the edges touch or cross. The check is the one from the exercises of [chapter 14](14-segment-intersection.md): the edges of a simple polygon meet only at its corners.

## How it is built

| Part | Job |
|---|---|
| `main.cpp` | starts the viewer and prints errors |
| `Viewer` | the window: events, button, texts |
| `Scene` | what every page can do: draw itself, react to a click, a key, the button |
| `Scenes.cpp` | the eight pages |
| `Canvas` | draws points, lines and shapes in geometry coordinates |

`Viewer` knows nothing about hulls or trees. It only talks to the current `Scene`:

```cpp
scenes[current]->Click(Canvas::ToGeometry(position));
scenes[current]->Draw(canvas);
```

Which page answers is decided while the program runs, because the functions are `virtual`. That is why a new page needs no change in `Viewer`.

## Adding a page of your own

1. In `Scenes.cpp`, derive a class from `Scene`, or from `PointsScene` if it shows a set of points. `PointsScene` already handles clicks, `R` and `C`.
2. Add it to `MakeScenes` at the end of the file.

A page that shows the bounding box of all points:

```cpp
class BoundsScene : public PointsScene {
public:
    BoundsScene() { Randomize(); }
    std::string Title() const override { return "Bounding box"; }

    void Draw(Canvas& canvas) const override {
        canvas.Outline(corners, Blue, 2.0f);
        for (const Point& point : points) canvas.Dot(point, Ink);
    }

protected:
    void Update() override {          // called whenever the points change
        corners.clear();
        if (points.empty()) return;
        double minX = points[0].getX(), maxX = minX, minY = points[0].getY(), maxY = minY;
        for (const Point& p : points) {
            minX = std::min(minX, p.getX());  maxX = std::max(maxX, p.getX());
            minY = std::min(minY, p.getY());  maxY = std::max(maxY, p.getY());
        }
        corners = { { minX, minY }, { maxX, minY }, { maxX, maxY }, { minX, maxY } };
    }

private:
    std::vector<Point> corners;
};
```

Calculate in `Update`, not in `Draw`. `Draw` runs 60 times per second, `Update` only when something changes.

## From geometry to pixels

![Geometry and screen coordinates](images/12-screen-coordinates.png)

In the geometry library the origin is in the middle and Y points up. On a screen the origin is the top left corner and Y points **down**. `Canvas::ToScreen` converts, with 30 pixels per unit in a window of 1400 × 900:

```text
screen x = 700 + 30 * x
screen y = 450 - 30 * y          the minus sign turns Y around
```

So the corner (6, 8) appears at (700 + 180, 450 − 240) = (880, 210). `Canvas::ToGeometry` does the reverse for mouse clicks.

## How a concave face is filled

SFML can only fill convex shapes. So concave faces are triangulated, and the triangles are drawn in one colour:

![The viewer with triangles](images/12-viewer-triangles.png)

## 3D without a 3D library

Page 5 draws a 3D hull with plain 2D triangles. Two ideas are enough:

1. **Turn** every point around an axis with sine and cosine, then simply ignore Z.
2. **Skip the back.** Seen from outside, the corners of each triangle run counter-clockwise. If they appear clockwise on the screen, we are looking at the back of the triangle. One call of `GetTurn` decides. On a convex shape, everything that is left is fully visible.

## The main loop

```cpp
while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
        HandleEvent(event);     // close the window, mouse, keys
    }
    scenes[current]->Advance(clock.restart().asSeconds());
    Draw();                     // clear, draw everything, show it
}
```

Most window programs and games have this shape. `Advance` gets the time since the last picture, so page 5 turns at the same speed on every computer.

## Things to try

1. Add the `BoundsScene` from above as page 9.
2. On page 4, switch from `GrahamScan` to `GiftWrapping`. Does the picture change?
3. On page 7, show the point count of each square with `canvas.Label`.
4. On page 8, use `BreadthFirstSearch` instead of `Dijkstra`. When do the paths differ?

[Contents](README.md) · Previous: [DCEL](11-dcel.md) · Next: [The tests](13-tests.md)
