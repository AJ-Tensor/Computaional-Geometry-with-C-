# 18. Range queries: KD-trees and range trees

[Contents](README.md) · Previous: [Binary search trees](17-binary-search-tree.md) · Next: [Quad trees](19-quad-trees.md)

**Source:** `geometry/spatial/KdTree`, `RangeTree` (`.h` and `.cpp`), `Box.h`

"Show all restaurants on this part of the map." "Which one is closest to me?" These are questions about points in the plane, and a search tree for single numbers cannot answer them well. Here are two trees that can.

## The KD-tree

A binary search tree splits by one number. A KD-tree splits by X at the first level, by Y at the second, by X again at the third, and so on.

![A KD-tree](images/18-kd-tree.png)

Each point cuts its own region in two. The tree always takes the **median**, the point in the middle, so both sides get the same number of points and the tree is balanced.

### No nodes at all

The code stores no node objects. It rearranges the list of points: the median goes to the middle, smaller ones before it, larger ones after it. Then both parts are treated the same way. "Left child" simply means "the middle of the front part".

`std::nth_element` does exactly this rearranging, without sorting everything.

### Searching

![Searching in a KD-tree](images/18-kd-search.png)

**All points in a box:** at every node, visit a side only if the box reaches into it. On the left, the whole grey half is skipped after one comparison. This takes O(√n + k) steps for k results.

**The nearest point:**

1. Go down the side where the target is, and remember the best point so far.
2. On the way back, ask at each node: is the dividing line closer than the best point?
3. Only if it is can the other side hold something better. Otherwise skip it.

```cpp
const KdTree tree(points);
const std::vector<Point> inside = tree.FindInBox(Box{ 0, 0, 10, 5 });   // minX, minY, maxX, maxY
if (auto nearest = tree.FindNearest(Point(3, 4))) {
    std::cout << *nearest;
}
```

With 200,000 random points, 1,000 nearest-point searches took about 2 ms on our test machine. Looking at every point took 2,400 ms.

## The range tree

This one splits by X only, but every node also keeps a list of its points **sorted by Y**.

![A range tree](images/18-range-tree.png)

To find all points in a box:

1. Cover the X range with as few complete nodes as possible. There are at most about 2 · log n of them.
2. In each of those nodes, X is settled. A binary search in its list finds the first Y that is large enough. Read on until Y is too large.

In the picture, "x1 to x5 and Y from 2 to 7" visits three short lists and finds 2, 7 and 3.

The lists are built from the bottom up: a parent's list is made by **merging** the two sorted lists of its children, which is faster than sorting again.

```cpp
const RangeTree tree(points);
tree.FindInBox(Box{ 0, 0, 10, 5 });
```

## Which one?

| | KD-tree | Range tree |
|---|---|---|
| Memory | O(n) | O(n log n) |
| Box query | O(√n + k) | O(log² n + k) |
| Nearest point | yes | no |
| Use it | almost always | many box queries, enough memory |

Neither can add points later: build a new tree when the points change.

## Traps

- **The border belongs to the box.** A point exactly on it is found.
- **The order of the results is not sorted.** Sort them if you need to.
- **2D only.** Z is ignored.

## Exercises

1. Why is the KD-tree always balanced, but the binary search tree from chapter 17 not?
2. A range tree holds 1,024 points. In how many Y lists does each point appear?

<details><summary>Answers</summary>

1. The KD-tree gets all points at once and can choose the median. The binary search tree must take the values in the order in which they arrive.
2. 11: once per level, and 1,024 = 2¹⁰ points need 10 levels plus the root. That is the log n in the memory.

</details>

[Contents](README.md) · Previous: [Binary search trees](17-binary-search-tree.md) · Next: [Quad trees](19-quad-trees.md)
