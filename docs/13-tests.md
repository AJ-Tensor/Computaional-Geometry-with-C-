# 13. The tests

[Contents](README.md) · Previous: [The viewer](12-viewer.md)

**Source:** `tests/TestFramework.h`, `main.cpp`, `CoreTests.cpp`, `OperationsTests.cpp`, `PolygonTests.cpp`

## Why test geometry?

Geometry code often looks right and works for the first example. Then it fails for a tiny shape, a clockwise one, or three points on a line. The tests hold those cases, so you can change the code without fear.

## A framework in about 50 lines

The project has its own small test framework:

```cpp
TEST(VectorProducts) {
    CHECK(Vector(1, 2, 3).dotProduct(Vector(4, 5, 6)) == 32);
    CHECK_THROWS(Vector().Normalized());
}
```

| Macro | Does |
|---|---|
| `TEST(Name)` | defines a test and adds it to the list of all tests |
| `CHECK(expression)` | reports a failure if the expression is false |
| `CHECK_THROWS(expression)` | reports a failure if nothing is thrown |

How does a test get into the list without anyone calling it? `TEST` also creates a small global object, and its constructor adds the function to the list. Global objects are created before `main` starts, so by then the list is complete.

A failed `CHECK` prints the expression, the file and the line, and the test goes on. The program returns 0 only if every test passes, so a build server can use it.

## What is covered

| File | Tests | Covers |
|---|---|---|
| `CoreTests.cpp` | 9 | [chapters 2 to 5](02-points-and-vectors.md) |
| `OperationsTests.cpp` | 10 | [chapters 6 to 8](06-orientation.md) |
| `PolygonTests.cpp` | 12 | [chapters 9 to 11](09-polygons.md) |

## Ideas worth copying

**Test at several sizes.** `OrientationDoesNotDependOnSize` runs the same checks from 1e-9 to 1e9. It catches fixed tolerances immediately.

**Test what must always be true.** For a random polygon you do not know the correct triangles. But you do know that there must be n − 2 of them, that none is flat, and that the areas add up:

```cpp
return triangles.size() == points.size() - 2
    && std::fabs(area - polygon.Area()) <= 1e-6 * polygon.Area();
```

For a DCEL, the same role is played by the pointer rules and Euler's formula ([chapter 11](11-dcel.md)).

**Use random input with a fixed seed.** `TriangulateRandomPolygons` tries 2400 polygons. `std::mt19937 random(12345)` gives the same ones on every run, so a failure can be repeated.

**Test the refusals.** `DcelRejectsBadSplits` checks that wrong input is turned down *and* that the DCEL is still intact afterwards.

## Adding a test

Write it in one of the three files. Nothing else needs to change:

```cpp
TEST(MidpointIsHalfwayBetween) {
    const Point a(2, 1), b(5, 5);
    CHECK(AlmostEqual(a + (b - a) * 0.5, Point(3.5, 3)));
}
```

## Where to go next

These are good next steps, roughly from easy to hard. The tools they need are already in the library.

| Topic | Builds on |
|---|---|
| Distance from a point to a segment | projection (chapter 7) |
| Point in polygon as a public function | the even-odd rule (chapter 11) |
| Intersection of two segments | `GetTurn` (chapter 6) |
| Convex hull | `GetTurn` and sorting |
| Checking that a polygon is simple | segment intersection |
| Monotone triangulation, O(n log n) | DCEL and splitting (chapter 11) |
| Delaunay triangulation and Voronoi diagrams | triangulation and the DCEL |

[Contents](README.md) · Previous: [The viewer](12-viewer.md)
