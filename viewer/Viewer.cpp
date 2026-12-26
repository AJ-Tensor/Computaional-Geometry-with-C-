#include "viewer/Viewer.h"

#include "geometry/polygon/Polygon.h"
#include "geometry/polygon/Triangulation.h"

#include <cstddef>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {
    constexpr unsigned int WindowWidth = 1400;
    constexpr unsigned int WindowHeight = 900;
    constexpr double Scale = 30.0;   // pixels per unit

    // Geometry coordinates (origin in the middle, Y up) to screen coordinates (Y down).
    sf::Vector2f ToScreen(const Tensor::Point& point) {
        return sf::Vector2f(
            static_cast<float>(WindowWidth * 0.5 + point.getX() * Scale),
            static_cast<float>(WindowHeight * 0.5 - point.getY() * Scale));
    }

    template <typename Points>
    sf::VertexArray ClosedLine(const Points& points, sf::Color color) {
        sf::VertexArray line(sf::LineStrip);
        for (const Tensor::Point& point : points) {
            line.append(sf::Vertex(ToScreen(point), color));
        }
        line.append(line[0]);
        return line;
    }

    void LoadFont(sf::Font& font) {
        // The first path is used when starting from Visual Studio, the second next to the .exe.
        if (!font.loadFromFile("assets/arial.ttf") && !font.loadFromFile("arial.ttf")) {
            throw std::runtime_error("Could not load arial.ttf");
        }
    }
}

Viewer::Viewer(const Tensor::DCEL_Polygon& polygon)
    : window(sf::VideoMode(WindowWidth, WindowHeight), "Computational Geometry") {
    window.setFramerateLimit(60);
    LoadFont(font);

    const std::vector<sf::Color> colors{
        sf::Color::Blue, sf::Color::Red, sf::Color::Green, sf::Color::Magenta, sf::Color::Cyan, sf::Color::Yellow };
    std::size_t colorIndex = 0;
    for (const auto& face : polygon.GetFaceList()) {
        if (face->IsBounded()) {
            AddFace(*face, colors[colorIndex++ % colors.size()]);
        }
    }
    for (const auto& vertex : polygon.GetVertexList()) {
        AddLabel(vertex->point);
    }

    button.setSize(sf::Vector2f(200.0f, 50.0f));
    button.setFillColor(sf::Color::Green);
    buttonText.setFont(font);
    buttonText.setString("Show triangles");
    buttonText.setCharacterSize(18);
    buttonText.setFillColor(sf::Color::Black);
    buttonText.setPosition(35.0f, 13.0f);
}

void Viewer::AddFace(const Tensor::DCEL_Face& face, sf::Color color) {
    // SFML can only fill convex shapes, so a face is filled triangle by triangle.
    const std::vector<Tensor::Point> boundary = face.BoundaryPoints();
    sf::VertexArray fill(sf::Triangles);
    for (const Tensor::Triangle& triangle : Tensor::Triangulate(Tensor::Polygon(boundary))) {
        for (const Tensor::Point& corner : triangle.Points) {
            fill.append(sf::Vertex(ToScreen(corner), color));
        }
        triangleLines.push_back(ClosedLine(triangle.Points, sf::Color::White));
    }
    fills.push_back(fill);
    outlines.push_back(ClosedLine(boundary, sf::Color::Black));
}

void Viewer::AddLabel(const Tensor::Point& point) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(1) << "(" << point.getX() << "," << point.getY() << ")";

    sf::Text label(text.str(), font, 12);
    label.setFillColor(sf::Color::Black);
    label.setOutlineColor(sf::Color::White);   // keeps the text readable on top of any face
    label.setOutlineThickness(2.0f);
    label.setPosition(ToScreen(point) + sf::Vector2f(5.0f, -17.0f));
    labels.push_back(label);
}

void Viewer::HandleEvent(const sf::Event& event) {
    if (event.type == sf::Event::Closed) {
        window.close();
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        const sf::Vector2f position = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        if (button.getGlobalBounds().contains(position)) {
            showTriangles = !showTriangles;
            buttonText.setString(showTriangles ? "Hide triangles" : "Show triangles");
        }
    }
}

void Viewer::Draw() {
    window.clear(sf::Color::White);
    for (const sf::VertexArray& fill : fills) {
        window.draw(fill);
    }
    if (showTriangles) {
        for (const sf::VertexArray& line : triangleLines) {
            window.draw(line);
        }
    }
    for (const sf::VertexArray& outline : outlines) {
        window.draw(outline);
    }
    for (const sf::Text& label : labels) {
        window.draw(label);
    }
    window.draw(button);
    window.draw(buttonText);
    window.display();
}

void Viewer::Run() {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            HandleEvent(event);
        }
        Draw();
    }
}
