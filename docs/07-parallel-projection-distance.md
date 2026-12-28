# 7. Parallel, projection and distance

[Contents](README.md) · Previous: [Orientation](06-orientation.md) · Next: [Intersection](08-intersection.md)

**Source:** `geometry/operations/Parallel`, `Projection`, `Distance` (`.h` and `.cpp`)

These three belong together: distance is calculated with a projection, and projecting a line needs a parallel test.

## Parallel

![Parallel tests](images/07-parallel.png)

There are really only two tests, and all seven functions use one of them:

| Compare | Test | Functions |
|---|---|---|
| two directions | cross product ≈ 0 | `VectorToVector`, `LineToLine`, `LineSegmentToLineSegment`, `PlaneToPlane` |
| a direction and a plane | dot product with the normal ≈ 0 | `VectorToPlane`, `LineToPlane`, `LineSegmentToPlane` |

The second row surprises people at first. A plane is stored by its *normal*, which stands at 90° to the surface. So a vector lies **along** the plane when it is **perpendicular** to the normal.

Two planes are parallel when their normals are, so `PlaneToPlane` uses the first test.

Opposite directions count as parallel, and lengths do not matter. A zero vector counts as parallel to everything.

## Projection: the closest point

Projecting a point means dropping it straight down, at 90°, onto the target. The place where it lands is the closest point there is.

### Point to line

![Projecting a point on a line](images/07-project-point-to-line.png)

```cpp
const Vector direction = line.GetDirection().Normalized();
return line.GetPoint() + direction * (pt - line.GetPoint()).dotProduct(direction);
```

Read it from the inside out:

1. `pt - line.GetPoint()` is the way from the line's origin to P.
2. The dot product with a unit vector is the length of its shadow on the line.
3. Walk that far along the line.

**Example from the picture:** P = (2, 5), L0 = (1, 1), direction (4, 2).

```text
u        = (4, 2) / 4.472   = (0.894, 0.447)
P - L0   = (1, 4)
shadow   = 1*0.894 + 4*0.447 = 2.683
result   = (1, 1) + 2.683 * u = (3.4, 2.2)
```

### Point and segment to plane

![Projecting on a plane](images/07-project-to-plane.png)

```cpp
return pt - normal * (pt - plane.getPlanePoint()).dotProduct(normal);
```

The dot product is now the height of P above the plane. Go back by that height, along the normal, and you are on the plane.

A segment stays straight when it is projected, so projecting its two ends is enough.

### Line to plane

`Projection::LineToPlane` projects the origin of the line, and removes from the direction the part that points along the normal:

```cpp
direction - normal * direction.dotProduct(normal)
```

A line that is perpendicular to the plane has no image line, because all of its points land on one spot. The function returns an empty `std::optional` in that case. [Chapter 8](08-intersection.md) shows how to use one.

## Distance

The distance to an object is the distance to its closest point, and that point is the projection. The code says exactly that:

```cpp
double PointToLine(const Point& pt, const Line& line) {
    return PointToPoint(pt, Projection::PointToLine(pt, line));
}
```

For the example above the distance from (2, 5) to (3.4, 2.2) is 3.13.

Distances are never negative. To find out on which *side* of a plane a point lies, use the sign of `(pt - planePoint).dotProduct(normal)`.

## Traps

- **A line is infinite.** `Distance::PointToLine` can return the distance to a point far beyond the piece you had in mind. There is no point-to-segment distance yet; exercise 3 shows how to write one.
- **Several functions are called `LineToPlane`.** The namespace tells them apart: `Parallel::` answers yes or no, `Projection::` gives the shadow, `Intersection::` gives the hit point, `Angle::` gives the angle.

## Exercises

1. Project (3, 4) on the X axis. What is the distance?
2. The plane is the ground, z = 0. Project the line through (1, 1, 5) with direction (1, 0, 1).
3. How would you calculate the distance from a point to a *segment*?

<details><summary>Answers</summary>

1. The projection is (3, 0) and the distance is 4.
2. The origin becomes (1, 1, 0). The direction loses its Z part and points along X. The library returns (0.707, 0, 0), because it makes the direction a unit vector before it removes the Z part.
3. Find t as in the projection, but limit it to the segment:

```cpp
double PointToSegment(const Point& p, const LineSegment& s) {
    const Vector d = s.GetDirection();
    const double lengthSquared = d.dotProduct(d);
    double t = 0.0;
    if (lengthSquared > 0.0) {
        t = (p - s.GetStartPoint()).dotProduct(d) / lengthSquared;
        t = std::clamp(t, 0.0, 1.0);   // <algorithm>
    }
    return Distance::PointToPoint(p, s.GetStartPoint() + d * t);
}
```

</details>

[Contents](README.md) · Previous: [Orientation](06-orientation.md) · Next: [Intersection](08-intersection.md)
