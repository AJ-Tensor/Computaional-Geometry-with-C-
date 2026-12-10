#pragma once
#include "Point.h"
#include "Conversion.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

// DCEL.h
// ------
// DCEL = Doubly Connected Edge List, a data structure that stores a planar subdivision
// (here: a polygon that can be cut into pieces) so neighbours can be found in O(1).
//
// It has three kinds of records:
//
//   Vertex    - a point, plus ONE half-edge that starts at it.
//   HalfEdge  - one DIRECTION of an edge. Every edge is stored as two half-edges (twins) that
//               point in opposite directions. A half-edge knows:
//                   origin       the vertex it starts at
//                   twin         the same edge, opposite direction (its destination is twin->origin)
//                   next / prev  the following / previous half-edge around the SAME face
//                   incidentFace the face on its side
//   Face      - a region. `outer` is one half-edge on its boundary; walking `next` from it visits
//               the whole boundary and comes back to the start.
//
//   For a triangle with corners A, B, C listed in this order, there are two faces:
//
//        inside face :  A->B, B->C, C->A      (the "even" half-edges, counter-clockwise here)
//        outside face:  B->A, C->B, A->C      (their twins, running the opposite way)
//
//   Every edge, e.g. A-B, therefore exists twice: A->B belongs to the inside face and its twin
//   B->A belongs to the outside face.
//
// Memory: DCEL_Polygon creates everything with `new` and now deletes it again in its destructor.
// Because it owns raw pointers, copying a DCEL_Polygon is disabled (a copy would delete twice).
//
// FIX list compared to the old version:
//   * Constructor: `(i - 2) % size` used an unsigned i, so for i == 0 the subtraction wrapped
//     around to a huge number and prev of the first edge pointed at the WRONG edge.
//   * SplitPolygon: no longer leaks memory (it allocated edges and then overwrote the pointers),
//     returns false instead of crashing when the two vertices cannot be joined, and checks that
//     the new diagonal really lies inside the polygon.
//   * Added the missing destructor (everything allocated with `new` leaked before).
//   * The debug printing ("Vertex!", "Edges!") in the constructor was removed.
//   * The operator<< functions are `inline`, so this header can be included in several .cpp files.
namespace Tensor {
	class  DCEL_Vertex;
	class  DCEL_Face;

	class DCEL_HalfEdge {
		friend std::ostream& operator<<(std::ostream& os, const DCEL_HalfEdge& pt);  // Friend function declaration
	public:
		DCEL_Vertex* origin;   // The starting vertex of this half-edge
		DCEL_HalfEdge* twin;   // The twin half-edge (same edge but opposite direction)
		DCEL_HalfEdge* next;   // The next half-edge in the cycle
		DCEL_HalfEdge* prev;   // The previous half-edge in the cycle
		DCEL_Face* incidentFace; // The face this half-edge borders	
		DCEL_HalfEdge(DCEL_Vertex* origin = nullptr, DCEL_HalfEdge* twin = nullptr, DCEL_HalfEdge* next = nullptr, DCEL_HalfEdge* prev = nullptr, DCEL_Face* incidentFace = nullptr) {
			this->origin = origin;
			this->twin = twin;
			this->next = next;
			this->prev = prev;
			this->incidentFace = incidentFace;
		}
	};
	class DCEL_Vertex {
		friend std::ostream& operator<<(std::ostream& os, const DCEL_Vertex& pt);  // Friend function declaration
	public:
		Point point;      // Coordinates
		DCEL_HalfEdge* edge;   // A half-edge originating from this vertex
		DCEL_Vertex(Point point, DCEL_HalfEdge* edge)
		{
			this->point = point;
			this->edge = edge;
		}
	};

	class DCEL_Face {
		friend std::ostream& operator<<(std::ostream& os, const DCEL_Face& pt);  // Friend function declaration
	public:
		DCEL_HalfEdge* outer;   // A half-edge on the boundary of this face (nullptr for the unbounded outside face)
		std::vector<DCEL_HalfEdge*> inner;   // The outside face keeps its boundary here
		DCEL_Face(DCEL_HalfEdge* outer, std::vector<DCEL_HalfEdge*> inner) {
			this->outer = outer;
			this->inner = inner;
		}
		DCEL_Face() : outer(nullptr) {}
	};

	class DCEL_Polygon {
	private:
		std::vector<DCEL_Vertex*> VertexList;
		std::vector<DCEL_HalfEdge*> HalfEdges;
		std::vector<DCEL_Face*> Faces;

		// ---- small 2D helpers used to validate a diagonal -------------------------------------

		// z component of (b - a) x (c - a); > 0 means a->b->c turns left.
		static double Cross(const Point& a, const Point& b, const Point& c) {
			return (b.getX() - a.getX()) * (c.getY() - a.getY()) - (b.getY() - a.getY()) * (c.getX() - a.getX());
		}

		// True when segments ab and cd cross each other at one point that is inside both of them.
		// (Touching at an end point does not count - the diagonal is allowed to touch its own ends.)
		static bool ProperlyCross(const Point& a, const Point& b, const Point& c, const Point& d) {
			double d1 = Cross(a, b, c), d2 = Cross(a, b, d), d3 = Cross(c, d, a), d4 = Cross(c, d, b);
			return ((d1 > TOLERANCE && d2 < -TOLERANCE) || (d1 < -TOLERANCE && d2 > TOLERANCE)) &&
				((d3 > TOLERANCE && d4 < -TOLERANCE) || (d3 < -TOLERANCE && d4 > TOLERANCE));
		}

		// Does point p lie on segment ab?
		static bool OnSegment(const Point& p, const Point& a, const Point& b) {
			if (std::fabs(Cross(a, b, p)) > TOLERANCE) return false;   // not even on the same line
			return p.getX() >= std::min(a.getX(), b.getX()) - TOLERANCE && p.getX() <= std::max(a.getX(), b.getX()) + TOLERANCE &&
				p.getY() >= std::min(a.getY(), b.getY()) - TOLERANCE && p.getY() <= std::max(a.getY(), b.getY()) + TOLERANCE;
		}

		// Ray casting ("even-odd rule"): shoot a ray to the right from p and count how many polygon
		// edges it crosses. An odd count means p is inside.
		static bool InsidePolygon(const Point& p, const std::vector<Point>& poly) {
			bool inside = false;
			for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
				const Point& a = poly[i];
				const Point& b = poly[j];
				if ((a.getY() > p.getY()) != (b.getY() > p.getY()) &&
					p.getX() < (b.getX() - a.getX()) * (p.getY() - a.getY()) / (b.getY() - a.getY()) + a.getX()) {
					inside = !inside;
				}
			}
			return inside;
		}

		// A valid diagonal v1-v2 of the face that `start` belongs to must
		//   * not cross any boundary edge of the face,
		//   * not pass through any other vertex of the face, and
		//   * lie INSIDE the face (a concave polygon can have vertex pairs whose connecting line
		//     runs through the outside).
		static bool IsValidDiagonal(const DCEL_HalfEdge* start, const DCEL_Vertex* v1, const DCEL_Vertex* v2) {
			std::vector<Point> boundary;                   // walk once around the face
			const DCEL_HalfEdge* e = start;
			do {
				boundary.push_back(e->origin->point);
				e = e->next;
			} while (e != start);

			const Point& a = v1->point;
			const Point& b = v2->point;
			for (size_t i = 0; i < boundary.size(); i++) {
				const Point& c = boundary[i];
				const Point& d = boundary[(i + 1) % boundary.size()];
				if (ProperlyCross(a, b, c, d)) return false;
				if (!(c == a) && !(c == b) && OnSegment(c, a, b)) return false;
			}
			Point mid((a.getX() + b.getX()) * 0.5, (a.getY() + b.getY()) * 0.5);
			return InsidePolygon(mid, boundary);
		}

	public:
		// Builds the DCEL of the polygon whose corners are given in order.
		// Result: 2 faces - the inside of the polygon and the unbounded outside.
		DCEL_Polygon(const std::vector<Point>& pointList) {
			size_t n = pointList.size();
			if (n < 3) {
				throw std::invalid_argument("DCEL_Polygon needs at least 3 points");
			}

			// 1. One vertex per point.
			for (size_t i = 0; i < n; i++) {
				VertexList.push_back(new DCEL_Vertex(pointList[i], nullptr));
			}

			// 2. One pair of twin half-edges per polygon edge (v[i] -> v[i+1]).
			//    HalfEdges[2*i]   goes v[i] -> v[i+1]   (inside face)
			//    HalfEdges[2*i+1] goes v[i+1] -> v[i]   (outside face, its twin)
			for (size_t i = 0; i < n; i++) {
				DCEL_Vertex* v1 = VertexList[i];
				DCEL_Vertex* v2 = VertexList[(i + 1) % n];

				DCEL_HalfEdge* e1 = new DCEL_HalfEdge(v1);
				DCEL_HalfEdge* e2 = new DCEL_HalfEdge(v2);

				e1->twin = e2;
				e2->twin = e1;

				if (v1->edge == nullptr) v1->edge = e1;   // every vertex remembers its outgoing inside edge

				HalfEdges.push_back(e1);
				HalfEdges.push_back(e2);
			}

			// 3. Link next/prev. The inside cycle runs forward through the even entries; the outside
			//    cycle (the twins) runs the same way around backwards.
			size_t m = HalfEdges.size();
			for (size_t i = 0; i < m; i += 2) {
				size_t nextIndx = (i + 2) % m;
				// FIX: the old `(i - 2) % size` wrapped around for i == 0 because i is unsigned.
				//      Adding m first keeps the value positive.
				size_t prevIndx = (i + m - 2) % m;

				HalfEdges[i]->next = HalfEdges[nextIndx];
				HalfEdges[i]->prev = HalfEdges[prevIndx];

				HalfEdges[i + 1]->next = HalfEdges[prevIndx + 1];
				HalfEdges[i + 1]->prev = HalfEdges[nextIndx + 1];
			}

			// 4. Create the two faces and tell every half-edge which face it borders.
			DCEL_Face* f1 = new DCEL_Face();   // the polygon interior
			DCEL_Face* f2 = new DCEL_Face();   // the unbounded outside
			Faces.push_back(f1);
			Faces.push_back(f2);

			f1->outer = HalfEdges[0];
			f2->inner.push_back(HalfEdges[1]);

			DCEL_HalfEdge* e = HalfEdges[0];
			do {
				e->incidentFace = f1;
				e = e->next;
			} while (e != HalfEdges[0]);

			e = HalfEdges[1];
			do {
				e->incidentFace = f2;
				e = e->next;
			} while (e != HalfEdges[1]);
		}

		// The DCEL owns the vertices, half-edges and faces, so it must free them.
		// Copying is disabled: a copy would contain the same raw pointers and delete them twice.
		DCEL_Polygon(const DCEL_Polygon&) = delete;
		DCEL_Polygon& operator=(const DCEL_Polygon&) = delete;
		~DCEL_Polygon() {
			for (size_t i = 0; i < HalfEdges.size(); i++) delete HalfEdges[i];
			for (size_t i = 0; i < VertexList.size(); i++) delete VertexList[i];
			for (size_t i = 0; i < Faces.size(); i++) delete Faces[i];
		}

		// Cuts the face that contains both v1 and v2 along the diagonal v1-v2 into two faces.
		//
		//   before:   one face with boundary ... -> v1 -> ... -> v2 -> ...
		//   after:    two faces; two NEW twin half-edges (v1->v2 and v2->v1) form the shared border.
		//
		// Returns true on success. Returns false, and changes nothing, when
		//   * a vertex is null or both vertices are the same,
		//   * the vertices are already neighbours (the "diagonal" would be an existing edge),
		//   * the vertices do not share a bounded face, or
		//   * the segment is not a valid diagonal (it leaves the polygon or crosses its boundary).
		bool SplitPolygon(DCEL_Vertex* v1, DCEL_Vertex* v2) {
			if (v1 == nullptr || v2 == nullptr || v1 == v2) return false;

			// origin1Edge / origin2Edge: half-edges leaving v1 / v2 that border the same face.
			DCEL_HalfEdge* origin1Edge = nullptr;
			DCEL_HalfEdge* origin2Edge = nullptr;
			if (!FindTheEdgeFromOrigin(v1, v2, &origin1Edge, &origin2Edge)) return false;

			if (origin1Edge->next->origin == v2 || origin1Edge->prev->origin == v2) return false;
			if (!IsValidDiagonal(origin1Edge, v1, v2)) return false;

			// Two new half-edges: newHalfEdge1 starts at v1, newHalfEdge2 starts at v2.
			DCEL_HalfEdge* newHalfEdge1 = new DCEL_HalfEdge(v1);
			DCEL_HalfEdge* newHalfEdge2 = new DCEL_HalfEdge(v2);

			HalfEdges.push_back(newHalfEdge1);
			HalfEdges.push_back(newHalfEdge2);

			DCEL_Face* prevFace = origin1Edge->incidentFace;   // the face that is being split

			newHalfEdge1->twin = newHalfEdge2;
			newHalfEdge2->twin = newHalfEdge1;

			// Re-wire the cycles: after going v2 -> ... -> v1 we take the new edge v1 -> v2 and
			// continue at v2's old edge (and the same the other way round).
			newHalfEdge1->next = origin2Edge;
			newHalfEdge2->next = origin1Edge;
			newHalfEdge1->prev = origin1Edge->prev;
			newHalfEdge2->prev = origin2Edge->prev;

			newHalfEdge1->next->prev = newHalfEdge1;
			newHalfEdge2->next->prev = newHalfEdge2;
			newHalfEdge1->prev->next = newHalfEdge1;
			newHalfEdge2->prev->next = newHalfEdge2;

			// One new face per cycle; every half-edge in the cycle is pointed at its new face.
			DCEL_Face* f1 = new DCEL_Face();
			f1->outer = newHalfEdge1;
			newHalfEdge1->incidentFace = f1;
			DCEL_HalfEdge* tempEdge = newHalfEdge1->next;
			while (tempEdge != newHalfEdge1) {
				tempEdge->incidentFace = f1;
				tempEdge = tempEdge->next;
			}

			DCEL_Face* f2 = new DCEL_Face();
			f2->outer = newHalfEdge2;
			newHalfEdge2->incidentFace = f2;
			tempEdge = newHalfEdge2->next;
			while (tempEdge != newHalfEdge2) {
				tempEdge->incidentFace = f2;
				tempEdge = tempEdge->next;
			}

			Faces.push_back(f1);
			Faces.push_back(f2);

			// The old face no longer exists: remove it from the list AND free it.
			std::vector<DCEL_Face*>::iterator it = std::find(Faces.begin(), Faces.end(), prevFace);
			if (it != Faces.end()) {
				Faces.erase(it);
				delete prevFace;
			}
			return true;
		}

		// Looks for a half-edge leaving v1 and a half-edge leaving v2 that border the SAME bounded
		// face. Returns false when there is none (the vertices share no face).
		//
		// To list all half-edges that start at a vertex we "rotate" around it:
		//     e -> e->twin->next -> ...   (twin ends at the vertex, its next starts there again)
		bool FindTheEdgeFromOrigin(DCEL_Vertex* v1, DCEL_Vertex* v2, DCEL_HalfEdge** edge1, DCEL_HalfEdge** edge2) {
			std::vector<DCEL_HalfEdge*> v1OriginatedEdges, v2OriginatedEdges;

			DCEL_HalfEdge* v1InitialEdge = v1->edge;
			DCEL_HalfEdge* v2InitialEdge = v2->edge;
			if (v1InitialEdge == nullptr || v2InitialEdge == nullptr) return false;

			v1OriginatedEdges.push_back(v1InitialEdge);
			DCEL_HalfEdge* tempEdge = v1InitialEdge->twin->next;
			while (tempEdge != v1InitialEdge) {
				v1OriginatedEdges.push_back(tempEdge);
				tempEdge = tempEdge->twin->next;
			}

			v2OriginatedEdges.push_back(v2InitialEdge);
			tempEdge = v2InitialEdge->twin->next;
			while (tempEdge != v2InitialEdge) {
				v2OriginatedEdges.push_back(tempEdge);
				tempEdge = tempEdge->twin->next;
			}

			for (size_t i = 0; i < v1OriginatedEdges.size(); i++) {
				DCEL_HalfEdge* ev1 = v1OriginatedEdges[i];
				// skip the unbounded outside face (it has no `outer` edge)
				if (ev1->incidentFace == nullptr || ev1->incidentFace->outer == nullptr) continue;
				for (size_t j = 0; j < v2OriginatedEdges.size(); j++) {
					DCEL_HalfEdge* ev2 = v2OriginatedEdges[j];
					if (ev1->incidentFace == ev2->incidentFace) {
						*edge1 = ev1;
						*edge2 = ev2;
						return true;
					}
				}
			}
			return false;
		}

		std::vector<DCEL_Vertex*> GetVertexList() {
			return VertexList;
		}
		std::vector<DCEL_HalfEdge*> GetEdgeList() {
			return HalfEdges;
		}
		std::vector<DCEL_Face*> GetFaceList() {
			return Faces;
		}

	};

	// Overloaded stream insertion operator for DCEL_HalfEdge
	// (`inline` so the header can be included from more than one .cpp file without linker errors)
	inline std::ostream& operator<<(std::ostream& os, const DCEL_HalfEdge& edge) {

		os << "HalfEdge[Origin: " << (edge.origin ? edge.origin->point : Point());
		os << ", Twin Origin: " << (edge.twin && edge.twin->origin ? edge.twin->origin->point : Point());
		os << ", Next: " << (edge.next ? edge.next->origin->point : Point());
		os << ", Prev: " << (edge.prev ? edge.prev->origin->point : Point()) << "]";
		return os;
	}

	// Overloaded stream insertion operator for DCEL_Vertex
	inline std::ostream& operator<<(std::ostream& os, const DCEL_Vertex& vertex) {
		os << "Vertex[Point: " << vertex.point
			<< ", HalfEdge Origin: " << (vertex.edge ? vertex.edge->origin->point : Point()) << "]";
		return os;
	}

	// Overloaded stream insertion operator for DCEL_Face
	inline std::ostream& operator<<(std::ostream& os, const DCEL_Face& face) {
		os << "Face[HalfEdge Origin: " << (face.outer ? face.outer->origin->point : Point()) << "]";
		return os;
	}

}
