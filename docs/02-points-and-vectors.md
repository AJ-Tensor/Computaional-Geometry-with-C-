# 2. Points and vectors

[Contents](README.md) · Previous: [Getting started](01-getting-started.md) · Next: [Vector products](03-vector-products.md)

**Source:** `geometry/core/Point.h`, `Point.cpp`, `Vector.h`, `Vector.cpp`

## The idea

A **point** is a position: "the shop is *here*." A **vector** is a movement: "walk 3 east and 4 north." Both are stored as three numbers, but they mean different things.

![Points and vectors](images/02-point-and-vector.png)

- **Left:** subtracting two points gives the way from one to the other. `B - A` starts at A and ends at B.
- **Middle:** adding a vector to a point moves the point.
- **Right:** a vector has no position. All four arrows are the same vector.

## Why two types?

Many libraries use one type for both. This one does not, so the compiler can catch mistakes:

| Expression | Result | Meaning |
|---|---|---|
| `Point - Point` | `Vector` | the way from one to the other |
| `Point + Vector` | `Point` | a moved point |
| `Point - Vector` | `Point` | a point moved backwards |
| `Vector + Vector` | `Vector` | one movement after another |
| `Point + Point` | does not compile | "shop + station" has no meaning |

When you do need the vector from the origin to a point, ask for it: `point.ToVector()`.

## Vector arithmetic

![Vector arithmetic](images/02-vector-arithmetic.png)

- `a + b`: put the start of b at the end of a.
- `a - b`: the arrow from the end of b to the end of a, when both start at the same place.
- `-a`: same length, opposite direction.
- `a * 1.5`: same direction, 1.5 times as long. Write the number on the right; `1.5 * a` is not defined.

## Length

The length comes from Pythagoras: `sqrt(x² + y² + z²)`. The code uses `std::hypot`:

```cpp
double Vector::magnitude() const {
    return std::hypot(X, Y, Z);
}
```

Why not `sqrt`? With x = 1e200, `x * x` is too large for a `double` and becomes infinity, although the length itself fits easily. `hypot` avoids that.

## Unit vectors

Dividing a vector by its length gives a vector of length 1 in the same direction. It is called a **unit vector**.

```cpp
Vector v(3, 4);                  // length 5
Vector u = v.Normalized();       // (0.6, 0.8); v is unchanged
v.Normalize();                   // now v itself is (0.6, 0.8)
```

The zero vector has no direction, so both functions throw `std::domain_error` for it. Call `HasDirection()` first if you are not sure.

## Traps

- **`==` is exact.** `Point(0.1 + 0.2, 0) == Point(0.3, 0)` is false. Use `AlmostEqual` for calculated values. [Chapter 4](04-tolerance.md) explains why.
- **`Normalize` and `Normalized` differ by two letters.** The first changes the vector; the second returns a copy.
- **Order matters in subtraction.** To go from A to B, write `B - A`: destination minus start.

## Exercises

1. A = (2, 1) and B = (5, 5). What is `B - A`, and how long is it?
2. How do you find the midpoint of A and B without adding two points?
3. Which of these compile: `p + v`, `v + p`, `p - q`, `v * 2`? (p, q are points and v is a vector.)

<details><summary>Answers</summary>

1. (3, 4), with length 5.
2. `A + (B - A) * 0.5`: start at A and go half of the way. Here that is (3.5, 3). The DCEL code uses this same expression.
3. `p + v`, `p - q` and `v * 2` compile. `v + p` does not, because only `Point + Vector` is defined.

</details>

[Contents](README.md) · Previous: [Getting started](01-getting-started.md) · Next: [Vector products](03-vector-products.md)
