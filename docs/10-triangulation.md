# 10. Triangulation

[Contents](README.md) · Previous: [Polygons](09-polygons.md) · Next: [DCEL](11-dcel.md)

**Source:** `geometry/polygon/Triangulation.h`, `Triangulation.cpp`, `Triangle.h`

## Why triangles?

Triangles are the simplest shape: always flat, always convex. Graphics cards draw them directly, and many calculations are easy for one triangle and hard for a general polygon. So we cut the polygon into triangles.

**Every simple polygon with n corners can be cut into exactly n − 2 triangles.** The sample has 13 corners, so it gives 11.

## What is an ear?

Take three corners in a row: *previous*, *current*, *next*. They form an **ear** when the triangle can be cut off without damaging the rest.

![What is an ear](images/10-what-is-an-ear.png)

Two conditions:

1. The corner at *current* points outward.
2. No other corner lies inside the triangle or on its border.

Every simple polygon with more than three corners has at least two ears (the "two ears theorem"). So there is always something to cut.

## The algorithm

```text
while at least 3 corners are left:
    find the first corner that is an ear
    save its triangle
    remove that corner
```

After a cut, one corner fewer is left and the rest is still a simple polygon, so the same step works again.

![All eleven steps](images/10-ear-clipping-steps.png)

These are the real steps of `Triangulate` for the sample polygon. In step 2 it skips corner 1, because that corner points inward, and takes corner 2 instead. Once corner 2 is gone, corner 1 points outward and becomes the next ear.

## The code, piece by piece

**Which turn means "outward"?** That depends on the order of the corners:

```cpp
const Turn convex = polygon.IsCounterClockwise() ? Turn::Left : Turn::Right;
const Turn reflex = polygon.IsCounterClockwise() ? Turn::Right : Turn::Left;
```

**The corners that are left.** The points are never moved. A list of indexes shrinks instead:

```cpp
std::vector<std::size_t> remaining(points.size());
std::iota(remaining.begin(), remaining.end(), std::size_t{ 0 });   // 0, 1, 2, ...
```

**Condition 1**, the corner points outward:

```cpp
if (GetTurn(a, b, c) != convex) {
    return false;
}
```

A straight corner is not an ear either, because its triangle would be flat.

**Condition 2**, no other corner is inside. A point is inside a triangle, or on its border, when it is never on the outer side of any of the three edges:

```cpp
return GetTurn(a, b, p) != outside
    && GetTurn(b, c, p) != outside
    && GetTurn(c, a, p) != outside;
```

**The result** is a list of `Triangle`. Each one holds its three points and their positions in the original polygon:

```cpp
for (const Triangle& t : Triangulate(polygon)) {
    std::cout << t.OriginalIndexes[0] << ' ' << t.OriginalIndexes[1] << ' '
              << t.OriginalIndexes[2] << "  area " << t.Area() << '\n';
}
```

```text
12 0 1  area 4
1 2 3  area 8
12 1 3  area 20
12 3 4  area 24
12 4 5  area 18
5 6 7  area 14
5 7 8  area 18
5 8 9  area 6
5 9 10  area 48
12 5 10  area 16
12 10 11  area 2
```

The areas add up to 178, the area of the polygon. That is a quick and strong check, and the tests use it.

## How fast is it?

There are n − 2 ears to cut. For each one, up to n corners are tried, and each try looks at up to n other corners. The worst case is therefore O(n³), though usually an ear is found early. That is fine for hundreds of corners. For very large polygons there are faster methods, such as splitting into [monotone pieces](15-polygon-partition.md) first.

## Traps

- **Self-crossing polygons.** If no ear can be found, `Triangulate` throws `std::invalid_argument`. But some crossing polygons are not detected, and then the triangles are wrong.
- **Holes** are not supported.
- **The result is not unique.** The same polygon can be cut in many ways. Ear clipping takes the first it finds, and that often gives long, thin triangles.

## Exercises

1. How many triangles does a polygon with 100 corners give?
2. Triangulate the L-shape (0,0), (4,0), (4,2), (2,2), (2,4), (0,4) by hand, always taking the first ear.
3. Why does the inside test also reject points *on the border* of the triangle?

<details><summary>Answers</summary>

1. 98.
2. (0, 1, 2), then (0, 2, 3), then (5, 0, 3), then (5, 3, 4). The areas are 4 + 2 + 4 + 2 = 12. Corner 0 becomes an ear in the third step because corners 1 and 2 are gone.
3. If a corner lies on the cutting line, cutting there makes the rest of the polygon touch itself, so it is no longer simple.

</details>

[Contents](README.md) · Previous: [Polygons](09-polygons.md) · Next: [DCEL](11-dcel.md)
