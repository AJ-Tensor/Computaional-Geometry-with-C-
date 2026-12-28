# 8. Intersection

[Contents](README.md) · Previous: [Parallel, projection, distance](07-parallel-projection-distance.md) · Next: [Polygons](09-polygons.md)

**Source:** `geometry/operations/Intersection`, `Angle` (`.h` and `.cpp`)

![Intersections](images/08-intersections.png)

## An answer that may not exist

A line that runs parallel to a plane never hits it. So the functions do not return a `Point`; they return a `std::optional<Point>`, a box that is either full or empty:

```cpp
if (auto hit = Intersection::LineToPlane(line, plane)) {
    std::cout << *hit << '\n';      // there is a point: open the box with *
} else {
    std::cout << "parallel\n";
}
```

Never use `*hit` without checking first.

## Line and plane

We know two facts about the point X we are looking for:

```text
X is on the line:      X = L0 + t*d
X is on the plane:     n · (X - P0) = 0
```

Put the first into the second and solve for t:

```text
n · (L0 + t*d - P0) = 0
t = n · (P0 - L0) / (n · d)
```

The code is the same formula:

```cpp
const double t = n.dotProduct(plane.getPlanePoint() - line.GetPoint()) / n.dotProduct(d);
return line.GetPoint() + d * t;
```

The bottom of the fraction, `n · d`, is zero exactly when the line is parallel to the plane. That is why the parallel test comes first: it also prevents a division by zero.

**Example from the picture:** the line starts at (1, 1, 5) with direction (1, 0, −1), and the plane is the ground, n = (0, 0, 1).

```text
t = (0,0,1) · ((0,0,0) - (1,1,5)) / ((0,0,1) · (1,0,-1)) = -5 / -1 = 5
X = (1, 1, 5) + 5 * (1, 0, -1) = (6, 1, 0)
```

## Plane and plane

Two planes that are not parallel meet in a line. A line needs a direction and a point.

**Direction.** The line lies in both planes, so it is perpendicular to both normals. The cross product gives exactly that: `d = n1 × n2`.

**Point.** Start at a point of the first plane, `base`, and move *inside* the first plane until you reach the second. The direction `d × n1` does this, because it is perpendicular to n1:

```cpp
const Point base = a.getPlanePoint();
const double c2 = n2.dotProduct(b.getPlanePoint() - base);   // how far away is the second plane?
const Point onBoth = base + d.crossProduct(n1) * (c2 / d.dotProduct(d));
```

Why divide by `d · d`? A step of `d × n1` brings you closer to the second plane by `n2 · (d × n1)`, and that equals `d · d`. So `c2 / (d · d)` is the number of steps needed.

**Example from the picture:** the planes x = 1 and z = 2, given with the points (1, 7, 7) and (9, 9, 2). The library returns the line through (1, 7, 2) with direction (0, −1, 0). Every point on it has x = 1 and z = 2.

## Line and line

`LineToLine` finds the point where two lines cross. In 3D there is a surprise: two lines can miss each other without being parallel, like a road and the bridge above it. They are called **skew** lines.

So the function calculates the two points where the lines come closest to each other. If they are the same point, the lines cross there. If not, the result is empty.

```cpp
Intersection::LineToLine(Line(Point(0, 0), Vector(1, 1)),
                         Line(Point(4, 0), Vector(-1, 1)));     // (2, 2)
```

## Angles

`operations/Angle.h` gives the angle between lines and planes, in radians:

| Function | Idea |
|---|---|
| `Angle::LineToLine` | the angle between the directions |
| `Angle::PlaneToPlane` | the angle between the normals |
| `Angle::LineToPlane` | 90° minus the angle to the normal |

Lines and planes have no front or back, so the result is always the smaller angle, from 0 to π/2.

## Traps

- **Parallel includes "the same".** A line that lies *in* the plane touches it everywhere, but there is no single point, so the result is empty. Two identical planes also give an empty result. To tell the cases apart, check whether `Distance::PointToPlane` is almost zero.
- **A line has no ends.** t may be negative, which means the hit is behind the origin. For a ray, accept only t ≥ 0. For a segment, only 0 ≤ t ≤ 1.
- **Almost parallel** objects meet very far away, and small input errors move that point a lot.

## Exercises

1. Where does the line from (0, 0, 10) with direction (1, 2, −5) meet the ground?
2. How can you use the two functions to find the point where three planes meet?

<details><summary>Answers</summary>

1. t = −10 / −5 = 2, so X = **(2, 4, 0)**.
2. Intersect the first two planes to get a line, then intersect that line with the third plane. Check the `optional` after each step:

```cpp
std::optional<Point> ThreePlanes(const Plane& a, const Plane& b, const Plane& c) {
    const auto line = Intersection::PlaneToPlane(a, b);
    return line ? Intersection::LineToPlane(*line, c) : std::nullopt;
}
```

</details>

[Contents](README.md) · Previous: [Parallel, projection, distance](07-parallel-projection-distance.md) · Next: [Polygons](09-polygons.md)
