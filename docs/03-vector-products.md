# 3. Dot product, cross product and angles

[Contents](README.md) · Previous: [Points and vectors](02-points-and-vectors.md) · Next: [Tolerance](04-tolerance.md)

**Source:** `geometry/core/Vector.cpp`

These two products are the most useful tools in the whole project. Learn what their results *mean* and the later chapters become easy.

## Dot product: how much do two vectors agree?

```text
a · b = ax*bx + ay*by + az*bz        (a number)
      = |a| * |b| * cos(angle)
```

![Dot product](images/03-dot-product.png)

The sign tells you about the angle, without calculating it:

| Result | Angle |
|---|---|
| positive | below 90°: roughly the same direction |
| zero | exactly 90° |
| negative | above 90°: roughly opposite |

The coloured bar is the "shadow" of b on a. If a has length 1, then `a · b` is exactly the length of that shadow, with a minus sign if it points backwards. That is how [projection](07-parallel-projection-distance.md) works.

## Cross product: how much do two vectors differ in direction?

```text
a × b = ( ay*bz - az*by,
          az*bx - ax*bz,
          ax*by - ay*bx )            (a vector)

|a × b| = |a| * |b| * sin(angle)
```

![Cross product](images/03-cross-product.png)

It gives you three things at once:

1. **An area.** The length of `a × b` is the area of the parallelogram. Half of it is the area of the triangle.
2. **A perpendicular.** `a × b` is at 90° to both a and b. That is how a plane gets its normal.
3. **A turn.** For vectors in the XY plane only Z is not zero, and its sign tells you whether b is to the left (+) or right (−) of a. That is how [orientation](06-orientation.md) works.

Order matters: `b × a` is `-(a × b)`.

### Worked example

a = (4, 1) and b = (2, 3):

```text
a · b = 4*2 + 1*3 = 11                      positive: angle below 90°
a × b = (0, 0, 4*3 - 1*2) = (0, 0, 10)      positive Z: b is to the left of a
```

The parallelogram has area 10, the triangle has area 5, and the angle is 42.27°.

## The angle between two vectors

The formula in most textbooks is `acos(a · b / (|a| * |b|))`. It has two problems on a computer:

![acos and atan2 compared](images/03-angle-acos-vs-atan2.png)

- **NaN.** For parallel vectors the fraction should be 1, but rounding can make it 1.0000000000000002. `acos` of that is not a number. The right-hand chart shows the result for the 1000 vector pairs from the tests: 707 of them fail. The exact number depends on the compiler.
- **Blindness.** Close to 0° the cosine hardly changes. For an angle of 1e-9 it rounds to exactly 1, so `acos` returns 0.

The library uses the sine and the cosine together:

```cpp
const Vector a = Normalized();
const Vector b = other.Normalized();
return std::atan2(a.crossProduct(b).magnitude(), a.dotProduct(b));
```

`atan2(sine, cosine)` is accurate for every angle and never leaves its valid range. The result is in **radians**, from 0 to π. Multiply by 180/π for degrees.

## Which one do I need?

| You want to know | Use |
|---|---|
| Are they perpendicular? | dot product is 0 |
| Are they parallel? | cross product is 0 |
| Same direction or opposite? | sign of the dot product |
| Left or right? | sign of the Z of the cross product |
| An area | length of the cross product |
| A direction perpendicular to both | the cross product itself |

## Exercises

1. Are (2, 3) and (−6, 4) perpendicular?
2. Find the area of the triangle (0, 0), (4, 0), (0, 3) with a cross product.
3. `GetAngleBetween` never returns a negative number. Why can it not tell left from right?

<details><summary>Answers</summary>

1. Yes: 2·(−6) + 3·4 = 0.
2. (4, 0) × (0, 3) has Z = 4·3 − 0·0 = 12. Half of that is **6**.
3. It uses the *length* of the cross product, which is never negative, so the sign is lost. In 3D "left" depends on the side you look from anyway. For 2D, use `GetTurn`.

</details>

[Contents](README.md) · Previous: [Points and vectors](02-points-and-vectors.md) · Next: [Tolerance](04-tolerance.md)
