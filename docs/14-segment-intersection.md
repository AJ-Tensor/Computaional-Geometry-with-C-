# 14. Segment intersection and the plane sweep

[Contents](README.md) · Previous: [The tests](13-tests.md) · Next: [Partitioning polygons](15-polygon-partition.md)

**Source:** `geometry/operations/SegmentIntersection.h`, `SegmentIntersection.cpp`

Where do these roads cross? Does this cable hit that wall? Many practical questions come down to finding where segments meet.

## Two segments

![Four cases](images/14-segment-cases.png)

Write both segments with a parameter, as in [chapter 5](05-lines-and-planes.md):

```text
first:   P + t*r      t from 0 to 1
second:  Q + u*s      u from 0 to 1
```

At the crossing both give the same point. Solving for t and u uses only 2D cross products:

```text
t = (Q - P) × s / (r × s)
u = (Q - P) × r / (r × s)
```

- If `r × s` is zero, the segments are parallel.
- If t **and** u are between 0 and 1, the segments cross.
- Otherwise the *lines* cross, but outside at least one segment. That is the third picture.

```cpp
const LineSegment a(Point(0, 0), Point(4, 4));
const LineSegment b(Point(0, 4), Point(4, 0));
if (auto hit = Intersection::SegmentToSegment(a, b)) {
    std::cout << *hit;      // Point(2, 2, 0)
}
```

## Many segments

With n segments you could test every pair. For 20,000 segments that is 200 million tests, although most segments are nowhere near each other.

The **plane sweep** avoids that. Move a vertical line from left to right and keep a list of the segments it touches, ordered from bottom to top. The key fact:

> Just before two segments cross, they are neighbours in that list.

So only neighbours have to be tested.

![Plane sweep](images/14-plane-sweep.png)

The line does not move smoothly. It jumps from **event** to event:

| Event | What happens in the list |
|---|---|
| a segment starts | insert it, test it against its two neighbours |
| a segment ends | remove it, test the two that are now neighbours |
| segments cross | they swap places, test their new neighbours |

A crossing that is found becomes a new event, further to the right. This method is called the **Bentley-Ottmann algorithm**.

```cpp
for (const SegmentCrossing& crossing : FindCrossings(segments)) {
    std::cout << crossing.point << ':';
    for (std::size_t i : crossing.segments) std::cout << ' ' << i;
    std::cout << '\n';
}
```

For the four segments in the picture:

```text
Point(3.625, 2.8125, 0): 0 1
Point(5.66667, 3.83333, 0): 0 2
Point(5.7561, 1.03659, 0): 1 3
```

## Reading the code

All three events are handled by one function, `HandleEvent`, because they often happen at the same point:

1. Find all segments through the point. The list is sorted, so they are next to each other and a binary search finds them.
2. If there are at least two, report a crossing.
3. Take them out. Put those that do not end here back, sorted by **slope**. That is their order just after the point, so the swap happens by itself.
4. Test the new neighbours above and below.

Rounding needs care. A crossing calculated from different pairs can differ in the last digits. `EventAt` therefore reuses an event that lies within the tolerance, so three segments through one point give one crossing, not three.

## Is it worth it?

Times for short random segments on our test machine:

| Segments | Crossings | Every pair | Plane sweep |
|---|---|---|---|
| 1,000 | 15 | 20 ms | 1 ms |
| 5,000 | 459 | 440 ms | 6 ms |
| 20,000 | 7,365 | 7,300 ms | 41 ms |

Your numbers will differ, but the trend will not. If nearly every pair crosses, testing all pairs is faster, because it is so simple.

## Traps

- **Parallel segments** never give a point from `SegmentToSegment`, even if they overlap. `FindCrossings` reports the two ends of an overlap.
- **Everything is 2D.** Z is ignored.

## Exercises

1. Do the segments (0,0)–(4,0) and (2,0)–(2,3) intersect? What are t and u?
2. How can `FindCrossings` tell you whether a polygon crosses itself?

<details><summary>Answers</summary>

1. Yes, they touch at (2, 0), with t = 0.5 and u = 0.
2. Pass in all its edges. A simple polygon with n corners gives exactly n crossings, the corners themselves, each with two segments. Anything else means that it touches or crosses itself.

</details>

[Contents](README.md) · Previous: [The tests](13-tests.md) · Next: [Partitioning polygons](15-polygon-partition.md)
