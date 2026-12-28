# 16. Convex hulls

[Contents](README.md) · Previous: [Partitioning polygons](15-polygon-partition.md) · Next: [Binary search trees](17-binary-search-tree.md)

**Source:** `geometry/hull/ConvexHull2D`, `ConvexHull3D` (`.h` and `.cpp`)

Put a rubber band around a set of nails and let go. The shape it takes is the **convex hull**: the smallest convex shape that contains all the points. It is used for collision tests, for finding outliers, and as the first step of many other algorithms.

## 2D: gift wrapping

![Gift wrapping](images/16-gift-wrapping.png)

Start at the leftmost point; it must be a corner. From there, look for the point that has **no other point to the right** of the way to it. Go there and repeat until you are back at the start.

`GetTurn` does all the work. If a candidate lies to the right of the best direction so far, it becomes the best:

```cpp
if (turn == Turn::Right) next = candidate;
```

Each corner looks at all n points, so h corners cost O(n · h). That is fast if the hull has few corners, and slow if all points lie on a circle.

## 2D: Graham scan

![Graham scan](images/16-graham-scan.png)

Sort the points from left to right. Then build the lower half: add the points one by one, and whenever the last three do **not** turn left, drop the middle one:

```cpp
while (chain.size() >= 2 && GetTurn(chain[chain.size() - 2], chain.back(), point) != Turn::Left) {
    chain.pop_back();
}
chain.push_back(point);
```

Going back from right to left gives the upper half. This version, with two halves, is by Andrew.

Why is it fast? There is a loop inside a loop, but every point is added once and dropped at most once per half. So the scan is O(n), and the sorting makes it O(n log n) in total.

```cpp
const std::vector<Point> hull = ConvexHull::GrahamScan(points);
```

| | Gift wrapping | Graham scan |
|---|---|---|
| Time | O(n · h) | O(n log n) |
| Good when | the hull has very few corners | always a safe choice |

Both return the corners counter-clockwise from the leftmost one, and leave out points in the middle of an edge.

## 3D: one point at a time

In space the hull is made of triangles instead of edges.

![The 3D hull](images/16-hull-3d.png)

1. Start with four points that do not lie in one plane: a tetrahedron.
2. Take the next point. If it is inside the hull, nothing happens.
3. If it is outside, it can **see** some of the triangles, like a lamp that shines on them. Remove those.
4. The rim of the hole is called the **horizon**. Connect each of its edges to the new point.

**Which triangles are visible?** Those with the point on their outer side. That is the triple product from [chapter 6](06-orientation.md): a positive volume means that the point is in front.

**How to find the horizon?** Every triangle lists its corners counter-clockwise, seen from outside. So two neighbours use their common edge in *opposite* directions. Write down the edges of all removed triangles. An edge whose opposite is missing had a neighbour that stayed: it is on the horizon.

```cpp
for (const auto& [from, to] : edges) {
    if (edges.count({ to, from }) == 0) {
        hull.push_back({ from, to, i });
    }
}
```

Each point looks at every triangle, which gives about O(n²). That is fine for a few thousand points.

```cpp
const auto triangles = ConvexHull::Incremental3D(points);
const double volume = ConvexHull::Volume(points, triangles);
```

Each triangle is three positions in your list of points. A cube gives 12 triangles, two for each side.

## Traps

- **Points on one line** (2D) give only the two ends. **Points in one plane** (3D) throw `std::invalid_argument`.
- **The 2D functions ignore Z.**

## Exercises

1. Find the hull of (0,0), (4,0), (4,4), (0,4), (2,2), (2,0).
2. All n points lie on a circle. Which 2D algorithm would you choose?
3. A 3D hull has 10 corners. How many triangles does it have?

<details><summary>Answers</summary>

1. The four corners of the square. (2,2) is inside, and (2,0) is in the middle of an edge.
2. The Graham scan. With h = n, gift wrapping takes O(n²).
3. 16. Euler's formula V − E + F = 2, together with 3F = 2E for triangles, gives F = 2V − 4.

</details>

[Contents](README.md) · Previous: [Partitioning polygons](15-polygon-partition.md) · Next: [Binary search trees](17-binary-search-tree.md)
