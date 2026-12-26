#include "geometry/polygon/DCEL.h"
#include "viewer/Viewer.h"

#include <exception>
#include <iostream>
#include <vector>

int main() {
    try {
        const std::vector<Tensor::Point> points{
            { -10, -4 }, { -6, 4 }, { -10, 8 }, { -2, 4 }, { 6, 8 }, { 4, 4 }, { 12, -2 },
            { 10, -4 }, { 4, -2 }, { 2, -10 }, { -4, -4 }, { -8, -6 }, { -10, -6 } };

        Tensor::DCEL_Polygon polygon(points);
        const auto& vertices = polygon.GetVertexList();
        if (!polygon.SplitPolygon(vertices[1].get(), vertices[3].get())) {
            std::cerr << "The polygon could not be split along that diagonal\n";
        }

        Viewer viewer(polygon);
        viewer.Run();
        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
