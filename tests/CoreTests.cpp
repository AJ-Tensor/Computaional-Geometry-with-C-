#include "geometry/core/Line.h"
#include "geometry/core/LineSegment.h"
#include "geometry/core/Plane.h"
#include "geometry/core/Point.h"
#include "geometry/core/Tolerance.h"
#include "geometry/core/Vector.h"
#include "tests/TestFramework.h"

#include <cmath>
#include <exception>
#include <type_traits>

using namespace Tensor;

namespace {
    const double Pi = std::acos(-1.0);
}

TEST(PointAndVectorArithmeticUsesTheRightTypes) {
    static_assert(std::is_same_v<decltype(Point() - Point()), Vector>);
    static_assert(std::is_same_v<decltype(Point() + Vector()), Point>);
    static_assert(std::is_same_v<decltype(Vector() + Vector()), Vector>);
    static_assert(!std::is_convertible_v<Point, Vector> && !std::is_convertible_v<Vector, Point>);

    CHECK(Point(3, 5, 7) - Point(1, 2, 3) == Vector(2, 3, 4));
    CHECK(Point(1, 2, 3) + Vector(2, 3, 4) == Point(3, 5, 7));
    CHECK(Point(1, 2, 3) - Vector(1, 2, 3) == Point());
}

TEST(EqualityIsExactAndAlmostEqualIsNot) {
    CHECK(Point(0.1 + 0.2, 0) != Point(0.3, 0));
    CHECK(AlmostEqual(Point(0.1 + 0.2, 0), Point(0.3, 0)));
    CHECK(AlmostEqual(Vector(0.1 + 0.2, 0), Vector(0.3, 0)));
    CHECK(!AlmostEqual(1.0, 1.001));
}

TEST(VectorProducts) {
    CHECK(Vector(1, 0, 0).crossProduct(Vector(0, 1, 0)) == Vector(0, 0, 1));
    CHECK(Vector(1, 2, 3).dotProduct(Vector(4, 5, 6)) == 32);
    CHECK(Vector(2, 3, 6).magnitude() == 7);
}

TEST(NormalizedReturnsACopyAndNormalizeChangesTheVector) {
    Vector v(3, 4);
    CHECK(AlmostEqual(v.Normalized(), Vector(0.6, 0.8)));
    CHECK(v == Vector(3, 4));
    v.Normalize();
    CHECK(AlmostEqual(v, Vector(0.6, 0.8)));
    CHECK_THROWS(Vector().Normalized());
}

TEST(AngleBetweenVectors) {
    CHECK(AlmostEqual(Vector(1, 0).GetAngleBetween(Vector(0, 5)), Pi / 2));
    CHECK(AlmostEqual(Vector(1, 0).GetAngleBetween(Vector(-2, 0)), Pi));
    CHECK_THROWS(Vector(1, 0).GetAngleBetween(Vector()));
}

TEST(AngleBetweenParallelVectorsIsNeverNaN) {
    bool allZero = true;
    for (int i = 1; i <= 1000; i++) {
        const Vector v(i * 0.1, i * 0.37, i * 0.73);
        const double angle = v.GetAngleBetween(v * 3);
        allZero = allZero && !std::isnan(angle) && angle < 1e-9;
    }
    CHECK(allZero);
}

TEST(LinesNeedADirection) {
    CHECK_THROWS(Line(Point(1, 1), Vector()));
    CHECK_THROWS(Line::FromPoints(Point(1, 1), Point(1, 1)));

    const Line line = Line::FromPoints(Point(1, 1), Point(4, 5));
    CHECK(line.GetPoint() == Point(1, 1));
    CHECK(line.GetDirection() == Vector(3, 4));
}

TEST(LineSegmentFromPointsOrOffset) {
    const LineSegment a(Point(1, 1), Point(4, 5));
    const LineSegment b(Point(1, 1), Vector(3, 4));
    CHECK(a.GetEndPoint() == b.GetEndPoint());
    CHECK(a.GetDirection() == Vector(3, 4));
}

TEST(PlaneFromTemporariesAndPoints) {
    const Plane plane(Vector(0, 0, 1), Point(0, 0, 5));
    CHECK(plane.getPlaneConst() == 5);
    CHECK(Plane(Point(0, 0, 5), Point(1, 0, 5), Point(0, 1, 5)).getPlaneNormal() == Vector(0, 0, 1));
    CHECK_THROWS(Plane(Vector(), Point()));
    CHECK_THROWS(Plane(Point(0, 0), Point(0.1, 0.3), Point(0.3, 0.9)));
}
