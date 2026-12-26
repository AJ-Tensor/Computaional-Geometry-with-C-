#include "geometry/core/Tolerance.h"
#include "geometry/operations/Distance.h"
#include "geometry/operations/Intersection.h"
#include "geometry/operations/Orientation.h"
#include "geometry/operations/Parallel.h"
#include "geometry/operations/Projection.h"
#include "tests/TestFramework.h"

#include <exception>

using namespace Tensor;

namespace {
    const Plane Ground(Vector(0, 0, 1), Point(0, 0, 0));
}

TEST(ClassifyPointCoversEveryPosition) {
    const Point a(0, 0), b(4, 0);
    CHECK(ClassifyPoint(a, b, Point(1, 1)) == PointPosition::Left);
    CHECK(ClassifyPoint(a, b, Point(1, -1)) == PointPosition::Right);
    CHECK(ClassifyPoint(a, b, Point(-1, 0)) == PointPosition::Behind);
    CHECK(ClassifyPoint(a, b, a) == PointPosition::Origin);
    CHECK(ClassifyPoint(a, b, Point(1, 0)) == PointPosition::Between);
    CHECK(ClassifyPoint(a, b, b) == PointPosition::Destination);
    CHECK(ClassifyPoint(a, b, Point(5, 0)) == PointPosition::Beyond);
}

TEST(CollinearToleratesRounding) {
    CHECK(Collinear(Point(0, 0), Point(0.1, 0.3), Point(0.3, 0.9)));
    CHECK(GetTurn(Point(0, 0), Point(0.1, 0.3), Point(0.3, 0.9)) == Turn::Collinear);
    CHECK(!Collinear(Point(0, 0), Point(1, 0), Point(2, 0.001)));
}

TEST(OrientationDoesNotDependOnSize) {
    for (double s : { 1e-9, 1e-3, 1.0, 1e3, 1e9 }) {
        CHECK(GetTurn(Point(0, 0), Point(s, 0), Point(s, s)) == Turn::Left);
        CHECK(GetTurn(Point(0, 0), Point(s, 0), Point(s, -s)) == Turn::Right);
        CHECK(GetTurn(Point(0, 0), Point(s, s), Point(3 * s, 3 * s)) == Turn::Collinear);
    }
}

TEST(Areas) {
    CHECK(TriangleArea(Point(0, 0), Point(4, 0), Point(0, 3)) == 6);
    CHECK(SignedArea({ { 0, 0 }, { 2, 0 }, { 2, 2 }, { 0, 2 } }) == 4);
    CHECK(SignedArea({ { 0, 0 }, { 0, 2 }, { 2, 2 }, { 2, 0 } }) == -4);
}

TEST(CoplanarPoints) {
    CHECK(Coplanar(Point(0, 0, 1), Point(0.1, 0, 1), Point(0, 0.7, 1), Point(0.3, 0.3, 1)));
    CHECK(!Coplanar(Point(0, 0, 0), Point(1, 0, 0), Point(0, 1, 0), Point(0, 0, 1)));
}

TEST(ParallelDoesNotDependOnLength) {
    CHECK(!Parallel::VectorToVector(Vector(0.0005, 0), Vector(0, 0.0005)));
    CHECK(Parallel::VectorToVector(Vector(1e6, 2e6, 3e6), Vector(0.1, 0.2, 0.3)));
    CHECK(Parallel::VectorToVector(Vector(1, 0), Vector(-1, 0)));
    CHECK(Parallel::LineToPlane(Line(Point(0, 0, 5), Vector(1, 1, 0)), Ground));
    CHECK(!Parallel::LineToPlane(Line(Point(0, 0, 5), Vector(0, 0, 1e-7)), Ground));
}

TEST(Projections) {
    CHECK(AlmostEqual(Projection::PointToLine(Point(3, 4), Line(Point(0, 0), Vector(10, 0))), Point(3, 0)));
    CHECK(AlmostEqual(Projection::PointToPlane(Point(1, 2, 5), Ground), Point(1, 2, 0)));

    const auto image = Projection::LineToPlane(Line(Point(1, 1, 5), Vector(1, 0, 1)), Ground);
    CHECK(image.has_value());
    CHECK(image && AlmostEqual(image->GetPoint(), Point(1, 1, 0)));
    CHECK(image && Parallel::VectorToVector(image->GetDirection(), Vector(1, 0)));
    CHECK(!Projection::LineToPlane(Line(Point(1, 1, 5), Vector(0, 0, 1)), Ground).has_value());
}

TEST(Distances) {
    CHECK(Distance::PointToPoint(Point(1, 1), Point(4, 5)) == 5);
    CHECK(AlmostEqual(Distance::PointToLine(Point(3, 4), Line(Point(0, 0), Vector(1, 0))), 4));
    CHECK(AlmostEqual(Distance::PointToPlane(Point(1, 2, -5), Ground), 5));
}

TEST(LineAndPlaneIntersection) {
    const auto hit = Intersection::LineToPlane(Line(Point(1, 1, 5), Vector(1, 0, -1)), Ground);
    CHECK(hit && AlmostEqual(*hit, Point(6, 1, 0)));
    CHECK(!Intersection::LineToPlane(Line(Point(0, 0, 5), Vector(1, 0, 0)), Ground).has_value());
}

TEST(PlaneAndPlaneIntersection) {
    // x = 1 and z = 2 meet in a line along Y.
    const auto line = Intersection::PlaneToPlane(Plane(Vector(5, 0, 0), Point(1, 7, 7)), Plane(Vector(0, 0, 3), Point(9, 9, 2)));
    CHECK(line.has_value());
    CHECK(line && AlmostEqual(line->GetPoint().getX(), 1) && AlmostEqual(line->GetPoint().getZ(), 2));
    CHECK(line && Parallel::VectorToVector(line->GetDirection(), Vector(0, 1, 0)));
    CHECK(!Intersection::PlaneToPlane(Ground, Plane(Vector(0, 0, -2), Point(0, 0, 9))).has_value());
}
