#pragma once

#include "geometry/core/Point.h"

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <vector>

namespace Tensor {

    // Throws std::invalid_argument unless there are at least 3 points and all have the same Z.
    // The polygon algorithms work in the XY plane, so a tilted polygon would give wrong results.
    void RequirePlanarPolygon(const std::vector<Point>& points);

    // A polygon whose corners are listed in order, clockwise or counter-clockwise.
    // It keeps its own copy of the points.
    class Polygon {
    public:
        // See RequirePlanarPolygon for what is accepted.
        explicit Polygon(std::vector<Point> points);

        const std::vector<Point>& GetPoints() const { return Points; }
        std::size_t Size() const { return Points.size(); }

        // Neighbours of a corner. The last corner is followed by the first.
        std::size_t NextIndex(std::size_t index) const { return (index + 1) % Points.size(); }
        std::size_t PreviousIndex(std::size_t index) const { return (index + Points.size() - 1) % Points.size(); }

        // Position of a point in the polygon, or empty when it is not a corner.
        std::optional<std::size_t> FindIndex(const Point& point) const;

        double Area() const;
        bool IsCounterClockwise() const;

    private:
        std::vector<Point> Points;
    };

    std::ostream& operator<<(std::ostream& os, const Polygon& polygon);
}
