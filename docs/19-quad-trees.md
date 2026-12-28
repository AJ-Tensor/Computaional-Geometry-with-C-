# 19. Quad trees

[Contents](README.md) · Previous: [Range queries](18-range-queries.md) · Next: [Graphs](20-graphs.md)

**Source:** `geometry/spatial/QuadTree.h`, `QuadTree.cpp`

A KD-tree cuts at the points. A quad tree cuts **space** itself: always in the middle, always into four equal squares. That makes it popular for games, maps, and meshes for simulations.

## Building it

Start with one square around all points. If a square holds more points than allowed, cut it into four and hand the points down. Repeat.

![Quad tree before and after balancing](images/19-quad-tree.png)

Crowded areas get many small squares, empty areas stay large. Only the **leaves**, the squares that are not cut, hold points.

```cpp
QuadTree tree(points);              // at most 1 point per leaf
QuadTree coarse(points, 10);        // at most 10
tree.FindInBox(Box{ 0, 0, 2, 2 });
```

A third parameter, `maxDepth`, limits the number of levels. Without it, two points at the same place would be cut forever: they never end up in different squares.

## Four quadrants, two bits

![Quadrants and neighbours](images/19-neighbour.png)

The children are numbered so that the number tells you the position: +1 for east, +2 for north. Moving to the mirrored square just flips one bit:

```text
north or south:   quadrant ^ 2       0 <-> 2,   1 <-> 3
east or west:     quadrant ^ 1       0 <-> 1,   2 <-> 3
```

## Finding a neighbour

Which square lies north of this one? There are two cases:

1. **It is a southern child** (0 or 1). The northern neighbour has the same parent: flip the bit, done.
2. **It is a northern child** (2 or 3). The neighbour lies outside the parent. Find the *parent's* northern neighbour first, with the same function, then take its mirrored child.

If the parent's neighbour is not cut, it is itself the answer. That is the right-hand picture: north of the small square 0.3 is the large square 2.

```cpp
const QuadTree::Node* north = QuadTree::Neighbour(node, Direction::North);   // null at the edge
```

## Balancing

For some uses, such as a mesh for a simulation, a huge square directly next to a tiny one is a problem. A quad tree is **balanced** when leaves that share a side differ by at most one level.

`Balance()` keeps a list of leaves to check:

1. Take a leaf. Does it have a neighbour more than one level smaller?
2. If so, cut it and put the four new leaves on the list.
3. The new squares may now be too small for a larger neighbour, so put that one on the list too.

In the picture the tree grows from 61 to 82 leaves. The orange squares are new. Note how the cuts spread out from the crowded corners.

"Balanced" means something else here than in chapter 17. There it was about the *height* of the tree, here about the *size of neighbours*.

## Traps

- **`Neighbour` may return a square that is cut.** Then there are smaller squares on that side. Check `IsLeaf()`.
- **`Balance` cuts leaves**, so a node that was a leaf may have children afterwards. The nodes themselves stay where they are.

## Exercises

1. Which quadrant lies diagonally opposite of 0, and how do you calculate it?
2. Why is `maxDepth` not needed when all points are different?

<details><summary>Answers</summary>

1. 3. Flip both bits: `0 ^ 3`.
2. Two different points are separated sooner or later, once the squares are smaller than their distance. The limit is still useful, because "later" can be very deep.

</details>

[Contents](README.md) · Previous: [Range queries](18-range-queries.md) · Next: [Graphs](20-graphs.md)
