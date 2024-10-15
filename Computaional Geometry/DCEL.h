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
		DCEL_Face() {}
	};

	class DCEL_Polygon {
	private:
		vector<DCEL_Vertex*> VertexList;
		vector<DCEL_HalfEdge*> HalfEdges;
		vector<DCEL_Face*> Faces;
	public:
		DCEL_Polygon(vector<Point> pointList) {

			for (size_t i = 0; i < pointList.size(); i++) {
				DCEL_Vertex* tempVertex = new DCEL_Vertex(pointList[i], nullptr);
				VertexList.push_back(tempVertex);
			}

			for (size_t i = 0; i < VertexList.size(); i++) {
				int nextInd = (i + 1) % VertexList.size();
				auto v1 = &VertexList[i];
				auto v2 = &VertexList[nextInd];

				DCEL_HalfEdge* e1 = new DCEL_HalfEdge(*v1);
				DCEL_HalfEdge* e2 = new DCEL_HalfEdge(*v2);

				e1->twin = e2;
				e2->twin = e1;

				if ((*v1)->edge == nullptr) (*v1)->edge = e1;
				//if (v2->edge == nullptr) v2->edge = e2;

				HalfEdges.push_back(e1);
				HalfEdges.push_back(e2);
			}

			std::cout << "Vertex!" << std::endl;

			for (size_t i = 0; i < VertexList.size(); i++) {
				cout << VertexList[i] << endl;
			}
			std::cout << "End!" << std::endl;

			for (size_t i = 0; i < HalfEdges.size(); i += 2) {
				int nextIndx = (i + 2) % HalfEdges.size();
				int prevIndx = (i - 2) % HalfEdges.size();

				HalfEdges[i]->next = HalfEdges[nextIndx];
				HalfEdges[i]->prev = HalfEdges[prevIndx];

				HalfEdges[i + 1]->next = HalfEdges[prevIndx + 1];
				HalfEdges[i + 1]->prev = HalfEdges[nextIndx + 1];
			}

			DCEL_Face* f1 = new DCEL_Face();
			DCEL_Face* f2 = new DCEL_Face();
			Faces.push_back(f1);
			Faces.push_back(f2);

			f1->outer = HalfEdges[0];
			f2->inner.push_back(HalfEdges[1]);

			f1->outer->incidentFace = f1;
			auto initEdge = f1->outer->next;
			while (initEdge != f1->outer)
			{
				initEdge->incidentFace = f1;
				initEdge = initEdge->next;
			}
			f2->inner[0]->incidentFace = f2;
			auto innerInit = f2->inner[0]->next;
			while (innerInit != f2->inner[0])
			{
				innerInit->incidentFace = f2;
				innerInit = innerInit->next;
			}
			std::cout << "Edges!" << std::endl;
			for (size_t i = 0; i < HalfEdges.size(); i++) {
				cout << *HalfEdges[i] << endl;
			}
			std::cout << "End!" << std::endl;

		}

		bool SplitPolygon(DCEL_Vertex* v1, DCEL_Vertex* v2) {
			DCEL_HalfEdge* origin1Edge= new DCEL_HalfEdge();
			DCEL_HalfEdge* origin2Edge = new DCEL_HalfEdge();
			FindTheEdgeFromOrigin(v1, v2, &origin1Edge, &origin2Edge);

			DCEL_HalfEdge* newHalfEdge1 = new DCEL_HalfEdge(v1);
			DCEL_HalfEdge* newHalfEdge2 = new DCEL_HalfEdge(v2);

			HalfEdges.push_back(newHalfEdge1);
			HalfEdges.push_back(newHalfEdge2);

			auto prevFace = origin1Edge->incidentFace;

			newHalfEdge1->twin = newHalfEdge2;
			newHalfEdge2->twin = newHalfEdge1;

			newHalfEdge1->next = origin2Edge;
			newHalfEdge2->next = origin1Edge;
			newHalfEdge1->prev = origin1Edge->prev;
			newHalfEdge2->prev = origin2Edge->prev;

			newHalfEdge1->next->prev = newHalfEdge1;
			newHalfEdge2->next->prev = newHalfEdge2;
			newHalfEdge1->prev->next = newHalfEdge1;
			newHalfEdge2->prev->next = newHalfEdge2;

			DCEL_Face* f1 = new DCEL_Face();
			f1->outer = newHalfEdge1;
			newHalfEdge1->incidentFace = f1;
			auto tempEdge = newHalfEdge1->next;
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

			auto it = find(Faces.begin(), Faces.end(), prevFace);

			if (it != Faces.end()) {
				Faces.erase(it);
				delete prevFace;
			}
			return true;
		}
		void FindTheEdgeFromOrigin(DCEL_Vertex* v1, DCEL_Vertex* v2, DCEL_HalfEdge** edge1, DCEL_HalfEdge** edge2) {
			vector<DCEL_HalfEdge*> v1OriginatedEdges, v2OriginatedEdges;

			auto v1InitialEdge = v1->edge;
			v1OriginatedEdges.push_back(v1InitialEdge);

			auto tempEdge = v1InitialEdge->twin->next;
			while (tempEdge != v1InitialEdge) {
				v1OriginatedEdges.push_back(tempEdge);
				tempEdge = tempEdge->twin->next;
			}

			auto v2InitialEdge = v2->edge;
			v2OriginatedEdges.push_back(v2InitialEdge);

			tempEdge = v2InitialEdge->twin->next;
			while (tempEdge != v2InitialEdge) {
				v2OriginatedEdges.push_back(tempEdge);
				tempEdge = tempEdge->twin->next;
			}

			for (auto ev1 : v1OriginatedEdges) {
				for (auto ev2 : v2OriginatedEdges) {
					if (ev1->incidentFace->outer != nullptr) {
						if (ev1->incidentFace == ev2->incidentFace) {
							*edge1 = ev1;
							*edge2 = ev2;
							return;
						}
					}
				}
			}
		}

		vector<DCEL_Vertex*> GetVertexList() {
			return VertexList;
		}
		vector<DCEL_HalfEdge*> GetEdgeList() {
			return HalfEdges;
		}
		vector<DCEL_Face*> GetFaceList() {
			return Faces;
		}

	};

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
