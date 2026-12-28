# 15. Art gallery and monotone pieces

[Contents](README.md) · Previous: [Segment intersection](14-segment-intersection.md) · Next: [Convex hulls](16-convex-hulls.md)

**Source:** `geometry/polygon/ArtGallery`, `MonotonePartition` (`.h` and `.cpp`)

Two uses of what you already know: one of triangulation, one of the DCEL.

## The art gallery problem

A gallery has the shape of a polygon. How many guards, each looking in all directions from one corner, are enough to see all of it?

**The art gallery theorem:** for n corners, n / 3 guards (rounded down) are always enough.

The proof is also the algorithm:

![Colours and guards](images/15-art-gallery.png)

1. Triangulate the polygon.
2. Colour the corners with three colours so that every triangle has all three.
3. Pick the colour that is used least, and put a guard on each of its corners.

Every triangle has a corner of that colour, and a guard at a corner sees the whole triangle. And the rarest of three colours is used at most n / 3 times.

The colouring is surprisingly easy. Ear clipping cuts corners off one by one, so we go through the triangles **backwards** and glue them on again. Each step adds one corner to two that already have colours, so there is only one choice:

```cpp
colours[ear] = 3 - colours[previous] - colours[next];   // the colours are 0, 1 and 2
```

For the sample polygon `PlaceGuards` returns the corners 2, 7, 9 and 12. That is 13 / 3 = 4. It may be more than necessary: finding the *smallest* number is a famously hard problem.

## Monotone polygons

A polygon is **y-monotone** when every horizontal line cuts it in one piece at most. Such polygons are easier to work with. They can, for example, be triangulated in O(n) steps.

What breaks the rule? Look at each corner and its two neighbours:

![Corner types](images/15-corner-types.png)

| Type | Neighbours | Points |
|---|---|---|
| Start | both below | outward |
| End | both above | outward |
| **Split** | both below | inward |
| **Merge** | both above | inward |
| Regular | one above, one below | either |

Only split and merge corners cause trouble. A polygon without them is monotone. So the goal is to draw a diagonal *up* from every split corner and *down* from every merge corner.

## The algorithm

Sweep a horizontal line from top to bottom. It keeps the edges that have the inside of the polygon on their right, sorted from left to right. Each edge remembers a **helper**: the last corner that could look left and see that edge.

| Corner | Action |
|---|---|
| Split | connect it to the helper of the edge on its left |
| Merge | becomes the helper, and waits |
| any later corner that replaces a waiting merge corner | connect the two |

![Monotone partition](images/15-monotone-partition.png)

The sample polygon has two split corners (8 and 10) and one merge corner (3). Three diagonals solve it: 5–3, 8–5 and 10–0.

```cpp
for (const auto& [a, b] : MonotoneDiagonals(polygon)) {
    std::cout << a << '-' << b << '\n';
}
const std::vector<Polygon> pieces = PartitionIntoMonotone(polygon);   // 4 pieces
```

`PartitionIntoMonotone` gives the diagonals to a [DCEL](11-dcel.md), which does the cutting. Every diagonal is checked there once more.

The edges are kept in a `std::map`, so finding "the edge on the left" is a binary search. The sweep takes O(n log n) steps. Checking and cutting in the DCEL adds up to O(n) for each diagonal.

## Corners at the same height

The sample polygon has many of them, such as 1, 3 and 5. The rule is: of two corners at the same height, the left one counts as higher. It is as if the page were turned by a tiny angle. With that, no two corners are ever level, and no special cases are needed.

## Exercises

1. How many guards does the theorem promise for a 20-corner gallery?
2. How many guards does a convex polygon really need?
3. A polygon has 4 split and 3 merge corners. What is the largest number of diagonals?

<details><summary>Answers</summary>

1. 6, because 20 / 3 is 6.67, rounded down.
2. One. From any corner of a convex polygon you see all of it.
3. 7, one for each. It can be fewer: in the second picture one diagonal removes a split and a merge corner together.

</details>

[Contents](README.md) · Previous: [Segment intersection](14-segment-intersection.md) · Next: [Convex hulls](16-convex-hulls.md)
