# 6. Orientation

[Contents](README.md) · Previous: [Lines and planes](05-lines-and-planes.md) · Next: [Parallel, projection, distance](07-parallel-projection-distance.md)

**Source:** `geometry/operations/Orientation.h`, `Orientation.cpp`

Triangulation and the DCEL both ask one small question again and again: *do I turn left or right here?* This chapter answers it.

## `GetTurn`: left, right or straight on

![The three turns](images/06-turn.png)

Walk from a to b, then on to c. Take the two vectors from a and look at the sign of their 2D cross product:

```cpp
const Vector u = Flat(b) - Flat(a);
const Vector v = Flat(c) - Flat(a);
const double cross = u.getX() * v.getY() - u.getY() * v.getX();
```

| Sign | Result |
|---|---|
| above the limit | `Turn::Left` (counter-clockwise) |
| below minus the limit | `Turn::Right` (clockwise) |
| in between | `Turn::Collinear` |

The limit is the scaled one from [chapter 4](04-tolerance.md). `Flat` drops Z, because left and right only make sense in a plane.

**Example:** a = (0, 0), b = (4, 0), c = (1, 1). u = (4, 0) and v = (1, 1), so cross = 4·1 − 0·1 = 4. Positive: a left turn.

## `ClassifyPoint`: seven possible places

`GetTurn` says "collinear" for every point on the line. Sometimes you need to know *where* on the line:

![The seven positions](images/06-classify-point.png)

The function decides in this order:

1. Is c at a or at b? → `Origin` or `Destination`
2. Does the path turn? → `Left` or `Right`
3. Does c lie backwards (`u · v < 0`)? → `Behind`
4. Is c nearer to a than b is? → `Between`, otherwise `Beyond`

The end points come first for a reason. Very close to a, the vector from a to c is so short that its direction is only rounding noise.

## `SignedArea`: area and direction in one number

![Signed area](images/06-signed-area.png)

Connect the first point to all the others and you get a fan of triangles. Half of each cross product is a triangle's area. Add them up:

```cpp
for (std::size_t i = 1; i + 1 < points.size(); i++) {
    const Vector u = points[i] - points[0];
    const Vector v = points[i + 1] - points[0];
    twiceArea += u.getX() * v.getY() - u.getY() * v.getX();
}
return 0.5 * twiceArea;
```

The L-shape gives 4 + 2 + 2 + 4 = 12.

It works for concave polygons too. There, some triangles of the fan can stick out of the polygon. They turn the other way, so their area is **negative** and cancels the extra part.

The sign of the total gives the order of the corners: positive is counter-clockwise, negative is clockwise. This is known as the **shoelace formula**. Measuring from the first point instead of the origin keeps the numbers small and so more accurate.

## The 3D functions

**`TriangleArea(a, b, c)`** is half the length of the cross product. It works for a triangle at any tilt and is never negative.

**`Collinear`** asks whether three points lie on one line, or whether two vectors share a direction. The cross product must be almost zero. The zero vector counts as collinear with everything.

**`Coplanar`** asks whether four points lie in one plane:

![Coplanar points](images/06-coplanar.png)

The three vectors from a span a slanted box. Its volume is the **triple product**:

```text
volume = | u · (v × w) |       u = b - a,  v = c - a,  w = d - a
```

If all four points lie in one plane, the box is flat and its volume is zero. Again the limit is scaled, this time by three lengths, because a volume contains three lengths.

## Summary

| Function | Dimensions | Asks |
|---|---|---|
| `GetTurn` | 2D | Which way does a → b → c turn? |
| `ClassifyPoint` | 2D | Where is c, seen from a → b? |
| `SignedArea` | 2D | How big, and in which order? |
| `TriangleArea` | 3D | How big? |
| `Collinear` | 3D | On one line? |
| `Coplanar` | 3D | In one plane? |

## Traps

- **The 2D functions ignore Z.** Two points above each other count as the same point.
- **`ClassifyPoint` needs two different points a and b.** With a = b there is no direction, and every other point comes out as `Beyond`.
- **Left and right swap when Y points down**, as it does on a screen. Do the geometry first and convert to pixels last.

## Exercises

1. a = (0, 0), b = (2, 2), c = (3, 1). Left or right?
2. Classify (6, 3) for a = (0, 0) and b = (4, 2).
3. What is `SignedArea` of (0,0), (0,2), (2,2), (2,0)?

<details><summary>Answers</summary>

1. cross = 2·1 − 2·3 = −4: **right**.
2. cross = 4·3 − 2·6 = 0, so it is on the line. The dot product is positive and the point is further away than b: **Beyond**.
3. **−4**. The square has area 4 and the corners run clockwise.

</details>

[Contents](README.md) · Previous: [Lines and planes](05-lines-and-planes.md) · Next: [Parallel, projection, distance](07-parallel-projection-distance.md)
