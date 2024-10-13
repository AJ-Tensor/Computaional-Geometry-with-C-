#pragma once
#include "Point.h"
#include <algorithm>
#include <vector>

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
		DCEL_HalfEdge* outer;   // A half-edge on the boundary of this face
		vector<DCEL_HalfEdge*> inner;
		DCEL_Face(DCEL_HalfEdge* outer, vector<DCEL_HalfEdge*> inner) {
			this->outer = outer;
			this->inner = inner;
		}
	};

	void createEdge(DCEL_Vertex* v1, DCEL_Vertex* v2, std::vector<DCEL_HalfEdge>& halfEdges) {
		//// Add two half-edges to the vector and get references to them
		//halfEdges.emplace_back(); // e1: v1 -> v2
		//halfEdges.emplace_back(); // e2: v2 -> v1 (twin)

		//DCEL_HalfEdge* e1 = &halfEdges[halfEdges.size() - 2];
		//DCEL_HalfEdge* e2 = &halfEdges[halfEdges.size() - 1];

		//// Set up e1 and e2 as twins and assign origin vertices
		//e1->origin = v1;
		//e2->origin = v2;

		//e1->twin = e2;  // e1's twin is e2
		//e2->twin = e1;  // e2's twin is e1

		//// Update the vertex pointers to point to these half-edges
		//if (!v1->edge) v1->edge = e1;
		//if (!v2->edge) v2->edge = e2;
		///*cout << *e1 << endl;
		//cout << *e2 << endl;*/
	}

	// Overloaded stream insertion operator for DCEL_HalfEdge
	std::ostream& operator<<(std::ostream& os, const DCEL_HalfEdge& edge) {

		os << "HalfEdge[Origin: " << (edge.origin ? edge.origin->point : Point());
		os << ", Twin Origin: " << (edge.twin && edge.twin->origin ? edge.twin->origin->point : Point());
		os << ", Next: " << (edge.next ? edge.next->origin->point : Point());
		os << ", Prev: " << (edge.prev ? edge.prev->origin->point : Point()) << "]";
		return os;
	}

	// Overloaded stream insertion operator for DCEL_Vertex
	std::ostream& operator<<(std::ostream& os, const DCEL_Vertex& vertex) {
		os << "Vertex[Point: " << vertex.point
			<< ", HalfEdge Origin: " << (vertex.edge ? vertex.edge->origin->point : Point()) << "]";
		return os;
	}

	// Overloaded stream insertion operator for DCEL_Face
	std::ostream& operator<<(std::ostream& os, const DCEL_Face& face) {
		os << "Face[HalfEdge Origin: " << (face.outer ? face.outer->origin->point : Point()) << "]";
		return os;
	}



}
