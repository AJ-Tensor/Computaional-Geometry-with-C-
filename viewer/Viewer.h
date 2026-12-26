#pragma once

#include "geometry/core/Point.h"
#include "geometry/polygon/DCEL.h"

#include <SFML/Graphics.hpp>

#include <vector>

// Shows a DCEL polygon in a window. All SFML code lives in this folder; the geometry library does
// not know about it.
class Viewer {
public:
    // Throws std::runtime_error if the font cannot be loaded.
    explicit Viewer(const Tensor::DCEL_Polygon& polygon);

    // Runs until the window is closed.
    void Run();

private:
    void AddFace(const Tensor::DCEL_Face& face, sf::Color color);
    void AddLabel(const Tensor::Point& point);
    void HandleEvent(const sf::Event& event);
    void Draw();

    sf::RenderWindow window;
    sf::Font font;

    std::vector<sf::VertexArray> fills;           // coloured triangles of each face
    std::vector<sf::VertexArray> outlines;        // border of each face
    std::vector<sf::VertexArray> triangleLines;   // edges of the triangles, shown on request
    std::vector<sf::Text> labels;

    sf::RectangleShape button;
    sf::Text buttonText;
    bool showTriangles = false;
};
