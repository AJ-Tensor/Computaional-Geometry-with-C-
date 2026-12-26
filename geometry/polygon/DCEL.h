#pragma once

#include "geometry/core/Point.h"

#include <iosfwd>
#include <memory>
#include <vector>

// DCEL = Doubly Connected Edge List. It stores a polygon that can be cut into pieces, so that
// neighbours can be found in O(1).
//
//   Vertex    a point, plus one half-edge that starts at it.
//   HalfEdge  one DIRECTION of an edge. Every edge is stored as two half-edges ("twins").
//   Face      a region. Walking `next` from one of its half-edges visits its whole boundary.
//
// For a triangle with corners A, B, C there are two faces:
//     inside face :  A->B, B->C, C->A   (runs in the same order as the input points)
//     outside face:  B->A, C->B, A->C   (the twins, running the opposite way)
namespace Tensor {

    struct DCEL_Vertex;
    struct DCEL_Face;

    // The pointers below only look at each other. DCEL_Polygon owns all the objects.
    struct DCEL_HalfEdge {
        DCEL_Vertex* origin = nullptr;        // the vertex it starts at
        DCEL_HalfEdge* twin = nullptr;        // same edge, opposite direction
        DCEL_HalfEdge* next = nullptr;        // following half-edge around the same face
        DCEL_HalfEdge* prev = nullptr;        // previous half-edge around the same face
        DCEL_Face* incidentFace = nullptr;    // the face it borders
    };

    struct DCEL_Vertex {
        Point point;
        DCEL_HalfEdge* edge = nullptr;        // one half-edge that starts here
    };

    struct DCEL_Face {
        DCEL_HalfEdge* outer = nullptr;       // one boundary half-edge; null for the outside face
        std::vector<DCEL_HalfEdge*> inner;    // the outside face keeps its boundary here

        bool IsBounded() const { return outer != nullptr; }

        // The corners of a bounded face, in order. Empty for the outside face.
        std::vector<Point> BoundaryPoints() const;
    };

    class DCEL_Polygon {
    public:
        // Creates two faces: the inside of the polygon and the unbounded outside.
        // Accepts the same points as Polygon (see RequirePlanarPolygon).
        explicit DCEL_Polygon(const std::vector<Point>& points);

        // Cuts the face that contains both vertices along the diagonal v1-v2.
        //
        // Returns false, and changes nothing, when a vertex is null, the vertices are the same or
        // already joined, they share no bounded face, or the diagonal would leave the face or
        // touch another part of its boundary.
        //
        // On success the old face is deleted, so do not keep pointers to it.
        bool SplitPolygon(DCEL_Vertex* v1, DCEL_Vertex* v2);

        const std::vector<std::unique_ptr<DCEL_Vertex>>& GetVertexList() const { return Vertices; }
        const std::vector<std::unique_ptr<DCEL_HalfEdge>>& GetEdgeList() const { return HalfEdges; }
        const std::vector<std::unique_ptr<DCEL_Face>>& GetFaceList() const { return Faces; }

    private:
        std::vector<std::unique_ptr<DCEL_Vertex>> Vertices;
        std::vector<std::unique_ptr<DCEL_HalfEdge>> HalfEdges;
        std::vector<std::unique_ptr<DCEL_Face>> Faces;
    };

    std::ostream& operator<<(std::ostream& os, const DCEL_Vertex& vertex);
    std::ostream& operator<<(std::ostream& os, const DCEL_HalfEdge& edge);
    std::ostream& operator<<(std::ostream& os, const DCEL_Face& face);
}
