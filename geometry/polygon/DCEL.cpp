#include "geometry/polygon/DCEL.h"

#include "geometry/operations/Orientation.h"
#include "geometry/polygon/Polygon.h"

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <utility>

namespace Tensor {

    namespace {
        bool OnSegment(const Point& p, const Point& a, const Point& b) {
            return ClassifyPoint(a, b, p) == PointPosition::Between;
        }

        // Do segments ab and cd cross at a point that is inside both of them?
        bool ProperlyCross(const Point& a, const Point& b, const Point& c, const Point& d) {
            const Turn c1 = GetTurn(a, b, c), d1 = GetTurn(a, b, d);
            const Turn a1 = GetTurn(c, d, a), b1 = GetTurn(c, d, b);
            const auto opposite = [](Turn s, Turn t) {
                return (s == Turn::Left && t == Turn::Right) || (s == Turn::Right && t == Turn::Left);
            };
            return opposite(c1, d1) && opposite(a1, b1);
        }

        // Even-odd rule: shoot a ray to the right and count the edges it crosses. Odd means inside.
        bool InsidePolygon(const Point& p, const std::vector<Point>& polygon) {
            bool inside = false;
            for (std::size_t i = 0, j = polygon.size() - 1; i < polygon.size(); j = i++) {
                const Point& a = polygon[i];
                const Point& b = polygon[j];
                if ((a.getY() > p.getY()) != (b.getY() > p.getY()) &&
                    p.getX() < (b.getX() - a.getX()) * (p.getY() - a.getY()) / (b.getY() - a.getY()) + a.getX()) {
                    inside = !inside;
                }
            }
            return inside;
        }

        // A valid diagonal stays inside the face and touches its boundary only at its two ends.
        bool IsValidDiagonal(const std::vector<Point>& boundary, const Point& a, const Point& b) {
            for (std::size_t i = 0; i < boundary.size(); i++) {
                const Point& c = boundary[i];
                const Point& d = boundary[(i + 1) % boundary.size()];
                if (ProperlyCross(a, b, c, d) || OnSegment(c, a, b) || OnSegment(a, c, d) || OnSegment(b, c, d)) {
                    return false;
                }
            }
            return InsidePolygon(a + (b - a) * 0.5, boundary);
        }

        // All half-edges that start at a vertex, found by rotating around it: the twin ends at the
        // vertex, so the edge after the twin starts there again.
        std::vector<DCEL_HalfEdge*> EdgesFrom(const DCEL_Vertex& vertex) {
            std::vector<DCEL_HalfEdge*> edges;
            DCEL_HalfEdge* edge = vertex.edge;
            do {
                edges.push_back(edge);
                edge = edge->twin->next;
            } while (edge != vertex.edge);
            return edges;
        }

        // Half-edges that leave v1 and v2 and border the same bounded face, or two nulls.
        std::pair<DCEL_HalfEdge*, DCEL_HalfEdge*> FindSharedFace(const DCEL_Vertex& v1, const DCEL_Vertex& v2) {
            const std::vector<DCEL_HalfEdge*> edges2 = EdgesFrom(v2);
            for (DCEL_HalfEdge* e1 : EdgesFrom(v1)) {
                if (!e1->incidentFace->IsBounded()) {
                    continue;
                }
                for (DCEL_HalfEdge* e2 : edges2) {
                    if (e1->incidentFace == e2->incidentFace) {
                        return { e1, e2 };
                    }
                }
            }
            return { nullptr, nullptr };
        }

        // Points every half-edge of the cycle that contains `start` at `face`.
        void AssignFace(DCEL_HalfEdge* start, DCEL_Face* face) {
            DCEL_HalfEdge* edge = start;
            do {
                edge->incidentFace = face;
                edge = edge->next;
            } while (edge != start);
        }
    }

    std::vector<Point> DCEL_Face::BoundaryPoints() const {
        std::vector<Point> points;
        if (outer == nullptr) {
            return points;
        }
        const DCEL_HalfEdge* edge = outer;
        do {
            points.push_back(edge->origin->point);
            edge = edge->next;
        } while (edge != outer);
        return points;
    }

    DCEL_Polygon::DCEL_Polygon(const std::vector<Point>& points) {
        RequirePlanarPolygon(points);
        const std::size_t n = points.size();

        for (const Point& point : points) {
            Vertices.push_back(std::make_unique<DCEL_Vertex>(DCEL_Vertex{ point }));
        }
        auto inside = std::make_unique<DCEL_Face>();
        auto outside = std::make_unique<DCEL_Face>();

        // Two half-edges per polygon edge:
        //     HalfEdges[2 * i]      v[i] -> v[i + 1]   inside face
        //     HalfEdges[2 * i + 1]  v[i + 1] -> v[i]   outside face
        for (std::size_t i = 0; i < 2 * n; i++) {
            HalfEdges.push_back(std::make_unique<DCEL_HalfEdge>());
        }
        for (std::size_t i = 0; i < n; i++) {
            const std::size_t following = (i + 1) % n;
            const std::size_t previous = (i + n - 1) % n;
            DCEL_HalfEdge& in = *HalfEdges[2 * i];
            DCEL_HalfEdge& out = *HalfEdges[2 * i + 1];

            in.origin = Vertices[i].get();
            in.twin = &out;
            in.next = HalfEdges[2 * following].get();
            in.prev = HalfEdges[2 * previous].get();
            in.incidentFace = inside.get();

            // The outside cycle runs around the polygon the other way.
            out.origin = Vertices[following].get();
            out.twin = &in;
            out.next = HalfEdges[2 * previous + 1].get();
            out.prev = HalfEdges[2 * following + 1].get();
            out.incidentFace = outside.get();

            Vertices[i]->edge = &in;
        }

        inside->outer = HalfEdges[0].get();
        outside->inner.push_back(HalfEdges[1].get());
        Faces.push_back(std::move(inside));
        Faces.push_back(std::move(outside));
    }

    bool DCEL_Polygon::SplitPolygon(DCEL_Vertex* v1, DCEL_Vertex* v2) {
        if (v1 == nullptr || v2 == nullptr || v1 == v2) {
            return false;
        }
        const auto [from1, from2] = FindSharedFace(*v1, *v2);
        if (from1 == nullptr) {
            return false;
        }
        if (from1->next == from2 || from2->next == from1) {
            return false;   // already joined by an edge
        }
        DCEL_Face* oldFace = from1->incidentFace;
        if (!IsValidDiagonal(oldFace->BoundaryPoints(), v1->point, v2->point)) {
            return false;
        }

        // Allocate everything first, so that running out of memory cannot leave a half-made split.
        auto newEdge1 = std::make_unique<DCEL_HalfEdge>();   // v1 -> v2
        auto newEdge2 = std::make_unique<DCEL_HalfEdge>();   // v2 -> v1
        auto face1 = std::make_unique<DCEL_Face>();
        auto face2 = std::make_unique<DCEL_Face>();
        HalfEdges.reserve(HalfEdges.size() + 2);
        Faces.reserve(Faces.size() + 2);

        // Before: ... -> v1 -> ... -> v2 -> ...   After: each new edge closes one of the two halves.
        newEdge1->origin = v1;
        newEdge1->twin = newEdge2.get();
        newEdge1->prev = from1->prev;
        newEdge1->next = from2;

        newEdge2->origin = v2;
        newEdge2->twin = newEdge1.get();
        newEdge2->prev = from2->prev;
        newEdge2->next = from1;

        for (DCEL_HalfEdge* edge : { newEdge1.get(), newEdge2.get() }) {
            edge->prev->next = edge;
            edge->next->prev = edge;
        }

        face1->outer = newEdge1.get();
        face2->outer = newEdge2.get();
        AssignFace(newEdge1.get(), face1.get());
        AssignFace(newEdge2.get(), face2.get());

        HalfEdges.push_back(std::move(newEdge1));
        HalfEdges.push_back(std::move(newEdge2));
        Faces.erase(std::find_if(Faces.begin(), Faces.end(),
            [oldFace](const std::unique_ptr<DCEL_Face>& face) { return face.get() == oldFace; }));
        Faces.push_back(std::move(face1));
        Faces.push_back(std::move(face2));
        return true;
    }

    std::ostream& operator<<(std::ostream& os, const DCEL_Vertex& vertex) {
        return os << vertex.point;
    }

    std::ostream& operator<<(std::ostream& os, const DCEL_HalfEdge& edge) {
        return os << edge.origin->point << " -> " << edge.twin->origin->point;
    }

    std::ostream& operator<<(std::ostream& os, const DCEL_Face& face) {
        if (!face.IsBounded()) {
            return os << "Outside face";
        }
        os << "Face:";
        for (const Point& point : face.BoundaryPoints()) {
            os << ' ' << point;
        }
        return os;
    }
}
