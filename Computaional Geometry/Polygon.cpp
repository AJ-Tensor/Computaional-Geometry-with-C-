#include "Polygon.h"
#include "Vector.h"
#include "Conversion.h"

// Polygon.cpp
// -----------
// A simple 2D polygon (in the XY plane) and its triangulation by "ear clipping".
//
// Ear clipping in one paragraph:
//   Three consecutive vertices (prev, current, next) form an "ear" when
//     1. the corner at `current` points outward (it is convex, not a reflex/dent corner), and
//     2. the triangle prev-current-next contains no other vertex of the polygon.
//   An ear can be cut off as a triangle. Remove `current`, and repeat on the smaller polygon
//   until only 3 vertices are left - those form the final triangle.
//   A polygon with n vertices always ends up as n - 2 triangles.

namespace Tensor {

	namespace {
		// 2D cross product (z component of (b - a) x (c - a)).
		//   > 0 : a -> b -> c turns left  (counter-clockwise)
		//   < 0 : a -> b -> c turns right (clockwise)
		//   = 0 : the three points are on one line
		double Cross2D(const Point& a, const Point& b, const Point& c) {
			return (b.getX() - a.getX()) * (c.getY() - a.getY())
				- (b.getY() - a.getY()) * (c.getX() - a.getX());
		}

		// Is point p inside (or on the border of) triangle abc?
		// `orient` is +1 if abc is counter-clockwise, -1 if clockwise.
		// p is inside when it lies on the same side (left for CCW, right for CW) of all three edges.
		bool InsideTriangle(const Point& p, const Point& a, const Point& b, const Point& c, double orient) {
			return Cross2D(a, b, p) * orient >= -TOLERANCE
				&& Cross2D(b, c, p) * orient >= -TOLERANCE
				&& Cross2D(c, a, p) * orient >= -TOLERANCE;
		}

		// Signed area of the whole polygon (shoelace formula).
		// Positive => the points are listed counter-clockwise, negative => clockwise.
		double SignedArea(const std::vector<PolygonVertex>& v) {
			double sum = 0.0;
			for (size_t i = 0; i < v.size(); i++) {
				const Point& a = v[i].current;
				const Point& b = v[(i + 1) % v.size()].current;
				sum += a.getX() * b.getY() - b.getX() * a.getY();
			}
			return 0.5 * sum;
		}
	}

	// Builds the vertex array. Every PolygonVertex stores the vertex itself plus pointers to its
	// previous and next neighbour (the polygon is circular: the last point is followed by the first).
	//
	// NOTE (known limitation, fine for a learning project): previous/next are pointers INTO the
	// caller's `pointList`, so that vector must stay alive and must not be resized while this
	// Polygon is used. The triangulation below does not depend on those pointers.
	Polygon::Polygon(std::vector<Point>& pointList) {
		// FIX: a polygon needs at least 3 points. With 1 or 2 points the old code indexed
		//      &pointList[i + 1] past the end of the vector.
		if (pointList.size() < 3) {
			return;
		}
		size_t listSize = pointList.size();
		for (size_t i = 0; i < listSize; i++) {
			Point* prev = &pointList[(i + listSize - 1) % listSize];   // wraps to the last point for i == 0
			Point* next = &pointList[(i + 1) % listSize];              // wraps to the first point for i == last
			vertexArray.push_back(PolygonVertex(pointList[i], prev, next));
		}
	}
	Polygon::~Polygon() {

	}

	vector<PolygonVertex> Polygon::GetVertexArray() {
		return this->vertexArray;
	}

	// Splits the polygon into triangles by ear clipping (see the explanation at the top of the file).
	//
	// FIX list compared to the old version:
	//   * Works for clockwise AND counter-clockwise input (the old code silently assumed clockwise
	//     and ran off the end of the array for counter-clockwise polygons).
	//   * A polygon with exactly 3 points now returns that triangle (it used to return nothing).
	//   * The "is another vertex inside this ear?" test now looks at ALL remaining vertices.
	//   * If no ear can be found (for example the input is self-intersecting) we stop instead of
	//     looping past the end of the array.
	vector<Triangle> Polygon::PolygonTriangulization() {
		vector<Triangle> triangles;
		size_t n = vertexArray.size();
		if (n < 3) {
			return triangles;
		}

		// +1 for counter-clockwise polygons, -1 for clockwise ones. "Convex corner" then simply means
		// "the cross product has the same sign as orient".
		double orient = SignedArea(vertexArray) >= 0 ? 1.0 : -1.0;

		// Work on a list of indices into vertexArray; clipping an ear just removes one index.
		vector<size_t> remaining;
		for (size_t i = 0; i < n; i++) {
			remaining.push_back(i);
		}

		// Cuts one triangle and remembers which original vertices it was made of.
		auto addTriangle = [&](size_t cur, size_t nxt, size_t prv) {
			vector<Point> trianglePoints{ vertexArray[cur].current, vertexArray[nxt].current, vertexArray[prv].current };
			Triangle triangle{ trianglePoints };
			triangle.OriginalIndexes = vector<int>{ (int)cur, (int)nxt, (int)prv };
			triangles.push_back(triangle);
			};

		while (remaining.size() > 3) {
			size_t m = remaining.size();
			bool earFound = false;

			for (size_t i = 0; i < m && !earFound; i++) {
				size_t prv = remaining[(i + m - 1) % m];
				size_t cur = remaining[i];
				size_t nxt = remaining[(i + 1) % m];
				const Point& pPrev = vertexArray[prv].current;
				const Point& pCur = vertexArray[cur].current;
				const Point& pNext = vertexArray[nxt].current;

				// 1. The corner must be convex. A reflex (dent) corner can never be an ear.
				if (Cross2D(pPrev, pCur, pNext) * orient <= TOLERANCE) {
					continue;
				}

				// 2. No other remaining vertex may lie inside the candidate triangle.
				bool blocked = false;
				for (size_t k = 0; k < m && !blocked; k++) {
					size_t other = remaining[k];
					if (other == prv || other == cur || other == nxt) {
						continue;
					}
					const Point& q = vertexArray[other].current;
					if (q == pPrev || q == pCur || q == pNext) {
						continue;   // duplicate coordinates of a triangle corner: ignore
					}
					if (InsideTriangle(q, pPrev, pCur, pNext, orient)) {
						blocked = true;
					}
				}
				if (blocked) {
					continue;
				}

				// It is an ear: cut it off and remove the tip vertex from the polygon.
				addTriangle(cur, nxt, prv);
				remaining.erase(remaining.begin() + i);
				earFound = true;
			}

			if (!earFound) {
				return triangles;   // not a simple polygon - give back what we have instead of crashing
			}
		}

		// Exactly three vertices left: that is the last triangle.
		addTriangle(remaining[0], remaining[1], remaining[2]);
		return triangles;
	}
}