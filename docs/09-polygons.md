# 9. Polygons

[Contents](README.md) · Previous: [Intersection](08-intersection.md) · Next: [Triangulation](10-triangulation.md)

**Source:** `geometry/polygon/Polygon.h`, `Polygon.cpp`

## A closed loop of points

A polygon is a list of corners in order. The last corner is joined to the first, and that closing edge is *not* stored: do not repeat the first point at the end.

![The sample polygon](images/09-sample-polygon.png)

This is the sample polygon used by the viewer and the tests. It has 13 corners and appears in every chapter from here on.

Some words you will meet:

| Word | Meaning |
|---|---|
| **simple** | no two edges cross or touch, except neighbours at their shared corner |
| **convex corner** | points outward, inner angle below 180° (corners 2, 4 and 9) |
| **reflex corner** | points inward, inner angle above 180° (corners 3, 5 and 8) |
| **convex polygon** | has no reflex corners |
| **concave polygon** | has at least one reflex corner |

## What is accepted

`RequirePlanarPolygon` checks the points, for `Polygon` and for the DCEL. It throws `std::invalid_argument` when:

- there are fewer than 3 points, or
- the points do not all have the same Z.

It does **not** check that the polygon is simple. That is up to you; [chapter 14](14-segment-intersection.md) shows a way.

## Walking around the loop

![Index wrap-around](images/09-wrap-around.png)

The remainder operator `%` turns a list into a circle:

```cpp
std::size_t NextIndex(std::size_t index) const { return (index + 1) % Points.size(); }
std::size_t PreviousIndex(std::size_t index) const { return (index + Points.size() - 1) % Points.size(); }
```

Why `+ Points.size()` in the second one? `std::size_t` has no negative numbers. `0 - 1` would become a gigantic number, not −1. Adding the size first keeps it positive.

## Area and order

```cpp
const Polygon polygon(points);
polygon.Area();                 // 178, never negative
polygon.IsCounterClockwise();   // false for the sample polygon
```

Both use [`SignedArea`](06-orientation.md). For the sample it is −178, so the corners run clockwise. Triangulation needs to know this, because "a left turn" means *outward* in one order and *inward* in the other.

## Finding a corner

`FindIndex(point)` returns the position of a corner, or an empty `optional`. It compares exactly, so use a point that you copied from the polygon, not one that you calculated.

## Exercises

1. For a polygon with 13 corners, what are `NextIndex(12)` and `PreviousIndex(0)`?
2. How can you make sure that a list of points is counter-clockwise?

<details><summary>Answers</summary>

1. 0 and 12.
2. Reverse it when it is not:

```cpp
if (SignedArea(points) < 0.0) {
    std::reverse(points.begin(), points.end());   // <algorithm>
}
```

</details>

[Contents](README.md) · Previous: [Intersection](08-intersection.md) · Next: [Triangulation](10-triangulation.md)
