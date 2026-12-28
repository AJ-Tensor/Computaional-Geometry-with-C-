# 11. DCEL: the doubly connected edge list

[Contents](README.md) · Previous: [Triangulation](10-triangulation.md) · Next: [The viewer](12-viewer.md)

**Source:** `geometry/polygon/DCEL.h`, `DCEL.cpp`

This is the hardest chapter. Take it slowly and keep the pictures in view.

## Why a list of points is not enough

A `Polygon` is good for one shape. But once you cut it into pieces, new questions come up: which piece is on the other side of this edge? Which edges meet at this corner? With separate lists of points you would have to search. A DCEL stores the answers as pointers, so each step to a neighbour takes the same short time, however large the shape is.

## The three parts

| Part | Stores |
|---|---|
| **Vertex** | a point, and one half-edge that starts there |
| **Half-edge** | origin, twin, next, prev, incidentFace |
| **Face** | one half-edge of its boundary |

A **face** is a region. The area around the polygon counts as a face too: the *outside face*.

## The half-edge

The central trick: every edge is stored **twice**, once in each direction. Each half belongs to the face on its own side.

![Anatomy of a half-edge](images/11-half-edge.png)

| Pointer | Meaning |
|---|---|
| `origin` | the vertex it starts at |
| `twin` | the other half: same edge, opposite direction |
| `next` | the following half-edge around the same face |
| `prev` | the one before it |
| `incidentFace` | the face it borders |

There is no pointer to the *end*, because you can already reach it: `edge->twin->origin`.

Some rules are always true. The tests check them for every edge:

```text
edge->twin->twin   == edge
edge->next->prev   == edge
edge->next->origin == edge->twin->origin
```

## A triangle as a DCEL

![A triangle as a DCEL](images/11-triangle-dcel.png)

Three vertices, three edges, so **six** half-edges, and two faces. The inside cycle follows the order of your points. The outside cycle runs the other way.

The constructor `DCEL_Polygon(points)` builds the same thing for any polygon. In its list, half-edge `2*i` is the inside half of edge i, and `2*i + 1` is its twin.

## Walking

**Around a face:** follow `next` until you are back at the start.

```cpp
const DCEL_HalfEdge* edge = face.outer;
do {
    std::cout << edge->origin->point << '\n';
    edge = edge->next;
} while (edge != face.outer);
```

It must be a `do ... while` loop. A normal `while` would stop before the first step, because the start and the end are the same edge.

**Around a vertex:** the twin comes back to the vertex, and the edge after the twin leaves it again.

![Rotating around a vertex](images/11-rotate-around-vertex.png)

```cpp
edge = edge->twin->next;
```

## Splitting a face

`SplitPolygon(v1, v2)` draws a new edge, a **diagonal**, between two vertices. One face becomes two.

![Before and after the split](images/11-split.png)

This is what the viewer does with the sample polygon:

```cpp
DCEL_Polygon polygon(points);
const auto& vertices = polygon.GetVertexList();
polygon.SplitPolygon(vertices[1].get(), vertices[3].get());   // returns true
```

| | Vertices V | Half-edges | Edges E | Faces F | V − E + F |
|---|---|---|---|---|---|
| before | 13 | 26 | 13 | 2 | 2 |
| after | 13 | 28 | 14 | 3 | 2 |

The last column never changes. That is **Euler's formula**, V − E + F = 2, and it is an excellent test for a DCEL.

### Step 1: find the shared face

Rotate around both vertices and look for two half-edges with the same bounded face. If there are none, the function returns false.

### Step 2: is the diagonal allowed?

![Accepted and rejected diagonals](images/11-valid-diagonals.png)

A diagonal must stay inside the face and touch its boundary only at its two ends. The code checks that it

- crosses no edge of the face,
- passes through no other corner, and
- has its **midpoint inside** the face.

The midpoint test is needed because a line can cross nothing and still be completely outside, like 0–2 in the picture. Vertices that are already joined by an edge are rejected as well.

To test the midpoint, the code shoots a ray to the right and counts the edges it crosses:

![Even-odd rule](images/11-point-in-polygon.png)

An odd number means inside, an even number means outside. Each crossing takes you through the border once. This is the **even-odd rule**, a famous little algorithm of its own.

### Step 3: change the links

![How the links change](images/11-split-links.png)

Before, one cycle visits all the corners. The two new half-edges each close one half of it:

```text
newEdge1:  v1 -> v2     prev = the edge that arrived at v1     next = the edge that leaves v2
newEdge2:  v2 -> v1     prev = the edge that arrived at v2     next = the edge that leaves v1
```

Then the neighbours are told about the new edges, the old face is removed, and every half-edge of the two new cycles gets its new face.

All memory is allocated *before* the first link changes. If memory runs out, an exception is thrown and the DCEL is still intact.

## Who owns what?

`DCEL_Polygon` owns all parts through `std::unique_ptr`. The raw pointers inside the parts only *look at* each other; never `delete` them.

## Traps

- **Old face pointers.** A successful split deletes the old face. Read the faces again from `GetFaceList()`.
- **The order of the faces changes.** Before a split, the inside face is first in the list. Afterwards the outside face is first and the new ones are at the end. Use `IsBounded()`, not a position.
- **The return value.** `SplitPolygon` returns false and changes nothing when the diagonal is not allowed. Check it.
- **The outside face** has no `outer`, and its `BoundaryPoints()` is empty.

## Exercises

1. How many half-edges and faces does a square have after one diagonal?
2. Write an expression for the face on the other side of `edge`.
3. `SplitPolygon(v0, v2)` returns false for the sample. Which check fails?
4. How many splits cut a polygon with n corners into triangles only?

<details><summary>Answers</summary>

1. 5 edges, so **10** half-edges, and **3** faces: two triangles and the outside.
2. `edge->twin->incidentFace`
3. The midpoint test. The line from corner 0 to corner 2 runs outside the polygon.
4. n − 3. Each split adds one face, we start with one bounded face, and we want n − 2.

</details>

[Contents](README.md) · Previous: [Triangulation](10-triangulation.md) · Next: [The viewer](12-viewer.md)
