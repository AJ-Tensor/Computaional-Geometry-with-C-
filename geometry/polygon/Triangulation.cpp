#include "geometry/polygon/Triangulation.h"

#include "geometry/operations/Orientation.h"

#include <cstddef>
#include <numeric>
#include <stdexcept>

namespace Tensor {

    namespace {
        // Is p inside triangle abc, or on its border? `outside` is the turn you make towards a point
        // that lies outside: Right for a counter-clockwise triangle, Left for a clockwise one.
        bool InsideTriangle(const Point& p, const Point& a, const Point& b, const Point& c, Turn outside) {
            return GetTurn(a, b, p) != outside
                && GetTurn(b, c, p) != outside
                && GetTurn(c, a, p) != outside;
        }
    }

    std::vector<Triangle> Triangulate(const Polygon& polygon) {
        const std::vector<Point>& points = polygon.GetPoints();
        const Turn convex = polygon.IsCounterClockwise() ? Turn::Left : Turn::Right;
        const Turn reflex = polygon.IsCounterClockwise() ? Turn::Right : Turn::Left;

        // Corners that have not been cut off yet, as positions in `points`.
        std::vector<std::size_t> remaining(points.size());
        std::iota(remaining.begin(), remaining.end(), std::size_t{ 0 });

        const auto isEar = [&](std::size_t prev, std::size_t cur, std::size_t next) {
            const Point& a = points[prev];
            const Point& b = points[cur];
            const Point& c = points[next];
            if (GetTurn(a, b, c) != convex) {
                return false;
            }
            for (const std::size_t other : remaining) {
                const Point& p = points[other];
                if (p == a || p == b || p == c) {
                    continue;   // a corner of the ear itself, or a duplicate of one
                }
                if (InsideTriangle(p, a, b, c, reflex)) {
                    return false;
                }
            }
            return true;
        };

        std::vector<Triangle> triangles;
        triangles.reserve(points.size() - 2);

        while (remaining.size() >= 3) {
            const std::size_t count = remaining.size();
            bool earFound = false;
            for (std::size_t i = 0; i < count && !earFound; i++) {
                const std::size_t prev = remaining[(i + count - 1) % count];
                const std::size_t cur = remaining[i];
                const std::size_t next = remaining[(i + 1) % count];
                if (isEar(prev, cur, next)) {
                    triangles.push_back(Triangle{ { points[prev], points[cur], points[next] }, { prev, cur, next } });
                    remaining.erase(remaining.begin() + static_cast<std::ptrdiff_t>(i));
                    earFound = true;
                }
            }
            if (!earFound) {
                throw std::invalid_argument("The polygon cannot be triangulated; it may cross itself or be flat");
            }
        }
        return triangles;
    }
}
