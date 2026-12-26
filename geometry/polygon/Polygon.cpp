#include "geometry/polygon/Polygon.h"

#include "geometry/core/Tolerance.h"
#include "geometry/operations/Orientation.h"

#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace Tensor {

    void RequirePlanarPolygon(const std::vector<Point>& points) {
        if (points.size() < 3) {
            throw std::invalid_argument("A polygon needs at least 3 points");
        }
        for (const Point& p : points) {
            if (!AlmostEqual(p.getZ(), points.front().getZ())) {
                throw std::invalid_argument("All points of a polygon must have the same Z");
            }
        }
    }

    Polygon::Polygon(std::vector<Point> points) : Points{ std::move(points) } {
        RequirePlanarPolygon(Points);
    }

    std::optional<std::size_t> Polygon::FindIndex(const Point& point) const {
        const auto it = std::find(Points.begin(), Points.end(), point);
        if (it == Points.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(it - Points.begin());
    }

    double Polygon::Area() const {
        return std::fabs(SignedArea(Points));
    }

    bool Polygon::IsCounterClockwise() const {
        return SignedArea(Points) > 0.0;
    }

    std::ostream& operator<<(std::ostream& os, const Polygon& polygon) {
        const std::vector<Point>& points = polygon.GetPoints();
        for (std::size_t i = 0; i < points.size(); i++) {
            os << i << ": " << points[i] << ", previous " << polygon.PreviousIndex(i) << ", next " << polygon.NextIndex(i) << '\n';
        }
        return os;
    }
}
