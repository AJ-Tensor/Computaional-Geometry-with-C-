#include "geometry/operations/Orientation.h"
#include "geometry/polygon/DCEL.h"
#include "geometry/polygon/Polygon.h"
#include "geometry/polygon/Triangulation.h"
#include "tests/TestFramework.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <random>

using namespace Tensor;

namespace {
    // The polygon shown by the viewer.
    const std::vector<Point> SamplePoints{
        { -10, -4 }, { -6, 4 }, { -10, 8 }, { -2, 4 }, { 6, 8 }, { 4, 4 }, { 12, -2 },
        { 10, -4 }, { 4, -2 }, { 2, -10 }, { -4, -4 }, { -8, -6 }, { -10, -6 } };

    // n - 2 triangles, none of them flat, that together have the area of the polygon.
    bool TriangulatesCorrectly(const std::vector<Point>& points) {
        const Polygon polygon(points);
        const std::vector<Triangle> triangles = Triangulate(polygon);
        double area = 0.0;
        for (const Triangle& triangle : triangles) {
            if (triangle.Area() <= 0.0) return false;
            area += triangle.Area();
        }
        return triangles.size() == points.size() - 2 && std::fabs(area - polygon.Area()) <= 1e-6 * polygon.Area();
    }

    // Checks every link of the DCEL, and that the bounded faces fill the original polygon.
    bool IsConsistent(const DCEL_Polygon& dcel, double expectedArea) {
        for (const auto& edge : dcel.GetEdgeList()) {
            if (edge->twin->twin != edge.get() || edge->next->prev != edge.get() || edge->prev->next != edge.get()) return false;
            if (edge->next->origin != edge->twin->origin || edge->next->incidentFace != edge->incidentFace) return false;
        }
        for (const auto& vertex : dcel.GetVertexList()) {
            if (vertex->edge->origin != vertex.get()) return false;
        }
        double area = 0.0;
        for (const auto& face : dcel.GetFaceList()) {
            if (face->IsBounded() && face->outer->incidentFace != face.get()) return false;
            area += std::fabs(SignedArea(face->BoundaryPoints()));
        }
        // Euler's formula for a connected planar graph: V - E + F = 2.
        const std::size_t v = dcel.GetVertexList().size(), e = dcel.GetEdgeList().size() / 2, f = dcel.GetFaceList().size();
        return v + f == e + 2 && std::fabs(area - expectedArea) <= 1e-6 * expectedArea;
    }

    // A random star-shaped polygon around (offset, offset).
    std::vector<Point> RandomPolygon(std::mt19937& random, double size, double offset, bool clockwise) {
        std::uniform_int_distribution<int> corners(4, 30);
        std::uniform_real_distribution<double> unit(0.0, 1.0);
        const int n = corners(random);
        std::vector<Point> points;
        for (int i = 0; i < n; i++) {
            const double angle = 2.0 * std::acos(-1.0) * (i + 0.8 * unit(random)) / n;
            const double radius = size * (0.2 + 0.8 * unit(random));
            points.push_back(Point(offset + radius * std::cos(angle), offset + radius * std::sin(angle)));
        }
        if (clockwise) std::reverse(points.begin(), points.end());
        return points;
    }
}

TEST(PolygonRejectsBadInput) {
    CHECK_THROWS(Polygon({ { 0, 0 }, { 1, 0 } }));
    CHECK_THROWS(Polygon({ { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 5 } }));
    CHECK_THROWS(DCEL_Polygon({ { 0, 0 }, { 1, 0 } }));
}

TEST(PolygonNeighboursWrapAround) {
    const Polygon polygon(SamplePoints);
    CHECK(polygon.NextIndex(12) == 0);
    CHECK(polygon.PreviousIndex(0) == 12);
    CHECK(polygon.FindIndex(Point(-2, 4)) == 3u);
    CHECK(!polygon.FindIndex(Point(99, 99)).has_value());
}

TEST(TriangulateSamplePolygon) {
    CHECK(Polygon(SamplePoints).Area() == 178);
    CHECK(TriangulatesCorrectly(SamplePoints));
    std::vector<Point> reversed(SamplePoints.rbegin(), SamplePoints.rend());
    CHECK(TriangulatesCorrectly(reversed));
}

TEST(TriangulateSmallPolygon) {
    CHECK(TriangulatesCorrectly({ { 0, 0 }, { 0.001, 0 }, { 0.001, 0.001 }, { 0, 0.001 } }));
}

TEST(TriangulateWithCornersOnStraightEdges) {
    CHECK(TriangulatesCorrectly({ { 0, 0 }, { 1, 0 }, { 2, 0 }, { 1, 2 } }));
    CHECK(TriangulatesCorrectly({ { 0, 0 }, { 1, 0 }, { 2, 0 }, { 2, 1 }, { 2, 2 }, { 1, 2 }, { 0, 2 }, { 0, 1 } }));
}

TEST(TriangulateRejectsFlatPolygon) {
    CHECK_THROWS(Triangulate(Polygon({ { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 } })));
}

TEST(TriangulateRandomPolygons) {
    std::mt19937 random(12345);
    int failures = 0;
    for (int i = 0; i < 400; i++) {
        for (double size : { 1e-6, 1.0, 1e6 }) {
            for (double offset : { 0.0, 100.0 * size }) {
                failures += TriangulatesCorrectly(RandomPolygon(random, size, offset, i % 2 == 0)) ? 0 : 1;
            }
        }
    }
    CHECK(failures == 0);
}

TEST(DcelStartsConsistent) {
    CHECK(IsConsistent(DCEL_Polygon(SamplePoints), 178));
}

TEST(DcelSplitSamplePolygon) {
    DCEL_Polygon dcel(SamplePoints);
    const auto& v = dcel.GetVertexList();
    CHECK(dcel.SplitPolygon(v[1].get(), v[3].get()));
    CHECK(dcel.GetFaceList().size() == 3);
    CHECK(IsConsistent(dcel, 178));

    // The new face is the triangle (-6,4), (-10,8), (-2,4).
    const auto isTriangle = [](const auto& face) { return face->BoundaryPoints().size() == 3; };
    const auto& faces = dcel.GetFaceList();
    const auto triangle = std::find_if(faces.begin(), faces.end(), isTriangle);
    CHECK(triangle != faces.end());
    if (triangle != faces.end()) {
        const Polygon corners((*triangle)->BoundaryPoints());
        CHECK(corners.FindIndex(Point(-6, 4)) && corners.FindIndex(Point(-10, 8)) && corners.FindIndex(Point(-2, 4)));
    }
}

TEST(DcelRejectsBadSplits) {
    DCEL_Polygon dcel(SamplePoints);
    const auto& v = dcel.GetVertexList();
    CHECK(!dcel.SplitPolygon(nullptr, v[1].get()));
    CHECK(!dcel.SplitPolygon(v[1].get(), v[1].get()));
    CHECK(!dcel.SplitPolygon(v[0].get(), v[1].get()));    // neighbours
    CHECK(!dcel.SplitPolygon(v[12].get(), v[0].get()));   // neighbours, wrapping around
    CHECK(!dcel.SplitPolygon(v[0].get(), v[2].get()));    // runs outside the polygon
    CHECK(dcel.SplitPolygon(v[1].get(), v[3].get()));
    CHECK(!dcel.SplitPolygon(v[3].get(), v[1].get()));    // already split there
    CHECK(!dcel.SplitPolygon(v[2].get(), v[5].get()));    // no longer in the same face
    CHECK(IsConsistent(dcel, 178));
}

TEST(DcelSplitSmallSquare) {
    DCEL_Polygon dcel({ { 0, 0 }, { 0.001, 0 }, { 0.001, 0.001 }, { 0, 0.001 } });
    const auto& v = dcel.GetVertexList();
    CHECK(dcel.SplitPolygon(v[0].get(), v[2].get()));
    CHECK(IsConsistent(dcel, 1e-6));
}

TEST(DcelRandomSplitsEndInTriangles) {
    // Trying every pair of corners must cut a polygon into exactly n - 2 triangles.
    std::mt19937 random(54321);
    int failures = 0;
    for (int i = 0; i < 100; i++) {
        const std::vector<Point> points = RandomPolygon(random, 1.0, 0.0, i % 2 == 0);
        DCEL_Polygon dcel(points);
        const auto& v = dcel.GetVertexList();
        for (std::size_t a = 0; a < v.size(); a++) {
            for (std::size_t b = a + 1; b < v.size(); b++) {
                dcel.SplitPolygon(v[a].get(), v[b].get());
            }
        }
        const bool ok = IsConsistent(dcel, Polygon(points).Area()) && dcel.GetFaceList().size() == points.size() - 2 + 1;
        failures += ok ? 0 : 1;
    }
    CHECK(failures == 0);
}
