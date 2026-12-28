# Computational Geometry with C++: the guide

This guide explains everything in this repository: the idea behind each piece, a picture of it, the code that does it, and the traps to avoid. Each chapter builds on the ones before it.

![The sample polygon in the viewer](images/12-viewer-triangles.png)

*What the project builds up to: a polygon stored as a DCEL, split into two faces, and triangulated.*

## Reading order

| # | Chapter | What you learn | Source |
|---|---|---|---|
| 1 | [Getting started](01-getting-started.md) | How the project is organised, built and run | the solution |
| 2 | [Points and vectors](02-points-and-vectors.md) | Why a position and a direction are different types | `core/Point`, `core/Vector` |
| 3 | [Dot product, cross product, angles](03-vector-products.md) | The two tools behind almost every algorithm here | `core/Vector` |
| 4 | [Tolerance](04-tolerance.md) | Why `==` fails, and how to compare safely | `core/Tolerance` |
| 5 | [Lines, segments and planes](05-lines-and-planes.md) | How to store infinite objects | `core/Line`, `LineSegment`, `Plane` |
| 6 | [Orientation](06-orientation.md) | Left or right? On the line? How big? | `operations/Orientation` |
| 7 | [Parallel, projection, distance](07-parallel-projection-distance.md) | Closest points and how far away they are | `operations/Parallel`, `Projection`, `Distance` |
| 8 | [Intersection](08-intersection.md) | Where a line or plane meets a plane | `operations/Intersection` |
| 9 | [Polygons](09-polygons.md) | A closed loop of points | `polygon/Polygon` |
| 10 | [Triangulation](10-triangulation.md) | Cutting any simple polygon into triangles | `polygon/Triangle`, `Triangulation` |
| 11 | [DCEL](11-dcel.md) | A structure that knows its neighbours | `polygon/DCEL` |
| 12 | [The viewer](12-viewer.md) | Drawing it all with SFML | `viewer/` |
| 13 | [The tests](13-tests.md) | Proving that it works | `tests/` |

## Which chapter answers my question?

| Question | Function | Chapter |
|---|---|---|
| Is this point left or right of a line? | `GetTurn`, `ClassifyPoint` | [6](06-orientation.md) |
| Are these three points on one line? | `Collinear` | [6](06-orientation.md) |
| What is the angle between two directions? | `Vector::GetAngleBetween` | [3](03-vector-products.md) |
| What is the closest point on a line or plane? | `Projection::PointToLine`, `PointToPlane` | [7](07-parallel-projection-distance.md) |
| Where does a line hit a plane? | `Intersection::LineToPlane` | [8](08-intersection.md) |
| What is the area of a polygon? | `Polygon::Area` | [9](09-polygons.md) |
| How do I fill a concave polygon? | `Triangulate` | [10](10-triangulation.md) |
| How do I cut a polygon in two? | `DCEL_Polygon::SplitPolygon` | [11](11-dcel.md) |

## How to use each chapter

1. Look at the picture first, then read the text.
2. Open the source file named at the top of the chapter and read it next to the explanation.
3. Do the exercises before you open the answers.

To see the pictures inside an editor, open the file in VS Code and press `Ctrl+Shift+V`. On GitHub they appear automatically.
