# 17. Binary search trees

[Contents](README.md) · Previous: [Convex hulls](16-convex-hulls.md) · Next: [Range queries](18-range-queries.md)

**Source:** `geometry/spatial/BinarySearchTree.h`

The next three chapters are about finding things fast. This is the simplest tool, for plain numbers. The later ones extend the same idea to points.

## The rule

Every node has at most two children. Everything in its **left** part is smaller, everything in its **right** part is larger.

![Search and range](images/17-search-tree.png)

To find a value, compare it with the node and go left or right. Each step skips a whole part of the tree.

The number of steps is at most the height h of the tree. If the tree is well balanced, a million values need only about 20 steps.

```cpp
BinarySearchTree<int> tree;
for (int value : { 50, 30, 70, 20, 40, 60, 80 }) {
    tree.Insert(value);
}
tree.Find(40);          // the node, or nullptr
tree.InOrder();         // 20 30 40 50 60 70 80
tree.Range(35, 65);     // 40 50 60
```

It is a template, so it works for any type that has `<`.

## Successor: the next larger value

1. **There is a right part:** the answer is its smallest value. Go right once, then left as far as possible.
2. **There is none:** go up until you come from a left child. That parent is the answer.

For 40 in the picture, case 2 applies. We go up to 30 coming from the right, so we continue. Then we reach 50 coming from the left: that is the answer.

`Predecessor` is the mirror image. To make going up possible, every node has a pointer to its parent.

## Erase

| The node has | Do |
|---|---|
| no children | remove it |
| one child | the child moves up into its place |
| two children | copy the successor's value into the node, then remove the successor |

![Erasing a node](images/17-erase.png)

The third case works because the successor is the smallest value on the right: larger than everything on the left, and smaller than the rest on the right. And it never has a left child itself, so removing it is one of the two easy cases.

## Range query in one dimension

"All values from 35 to 65": go down to the first value that is not below 35, then follow `Successor` until a value is above 65. This takes O(h + k) steps for k results.

## The weak spot

Insert 1, 2, 3, 4, ... in that order. Each value goes to the right of the last one. The tree becomes a single long chain, h equals n, and the search is as slow as in a plain list.

**Balanced** trees, such as red-black trees, rearrange themselves so that h stays near log n. `std::set` and `std::map` are normally built that way. Use them in real programs, and this class to understand how they work inside. The partition in [chapter 15](15-polygon-partition.md) uses a `std::map` for this reason.

## Traps

- **`Erase` can move values between nodes**, so do not keep node pointers across it.
- **Deep trees and recursion.** Normally each node would delete its children, which delete theirs, one function call per level. A chain of a hundred thousand nodes could overflow the stack. The destructor here takes the tree apart in a loop instead.

## Exercises

1. Insert 5, 2, 8, 1, 9 and draw the tree. What is its height, counted in edges?
2. What is the successor of 40 after 50 has been erased from the tree in the picture?

<details><summary>Answers</summary>

1. 5 on top, 2 and 8 below, 1 to the left of 2, and 9 to the right of 8. The height is 2.
2. 60, because it has taken the place of 50.

</details>

[Contents](README.md) · Previous: [Convex hulls](16-convex-hulls.md) · Next: [Range queries](18-range-queries.md)
