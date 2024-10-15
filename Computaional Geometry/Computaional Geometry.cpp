// Computaional Geometry.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <string>
#include <iostream>
#include <string>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include <sstream>
#include <iomanip>

#include "Point.h"
#include "Vector.h"
#include "Line.h"
#include "Plane.h"
#include "Geo_Calculations.h"
#include "LineSegment.h"
#include "Conversion.h"
#include "Distance.h"
#include "Projection.h"
#include "Parallal.h"
#include "Intersection.h"
#include "Polygon.h"
#include "DCEL.h"

using namespace std;
using namespace Tensor;

int main() {

	// Create a window
	sf::RenderWindow window(sf::VideoMode(WindowWidth, WindowHeight), "SFML Line Plot with Center Origin");
	/*Point A(-10, -4);
	Point B(-6, 4);
	Point C(-10, 8);
	Point D(-2, 4);
	Point E(6, 8);
	Point F(4, 4);
	Point G(12, -2);
	Point H(10, -4);
	Point I(4, -2);
	Point J(2, -10);
	Point K(-4, -4);
	Point L(-8, -6);
	Point M(-10, -6);
	std::vector<Point> pointList{ A,B,C,D,E,F,G,H,I,J,K,L,M };*/
	Point A(5, 6);
	Point B(10, 6);
	Point C(15, 9);
	Point D(10, 12);
	Point E(5, 12);
	Point F(0, 9);
	std::vector<Point> pointList{ A,B,C,D,E,F };
	Polygon myPolygon{ pointList };

	DCEL_Polygon dcelPolygon{ pointList };
	auto vertexList = dcelPolygon.GetVertexList();
	dcelPolygon.SplitPolygon(vertexList[1],vertexList[3]);
	//auto triangles = myPolygon.PolygonTriangulization();

	vector<sf::Color> allColor{ sf::Color::Black,sf::Color::Blue ,sf::Color::Red ,sf::Color::Green ,sf::Color::Magenta ,sf::Color::Cyan,sf::Color::Yellow };
	int colorIndex = 0;

	vector<vector<sf::Vector2f>> polygonPoints;
	std::vector<sf::Text> labels;
	vector<sf::ConvexShape> polygons;
	//// Load a font for the text
	sf::Font font;
	if (!font.loadFromFile("arial.ttf")) {
		return -1; // Handle error if the font file is not found
	}

	auto edgeList = dcelPolygon.GetEdgeList();
	auto faceList = dcelPolygon.GetFaceList();

	for (size_t i = 0; i < faceList.size(); i++) {
		if (faceList[i]->outer != nullptr) {

			vector<DCEL_HalfEdge*> tempHalfEdges{ faceList[i]->outer };
			auto tempEdge = faceList[i]->outer->next;
			while (tempEdge != tempHalfEdges.front()) {
				tempHalfEdges.push_back(tempEdge);
				tempEdge = tempEdge->next;
			}

			vector<sf::Vector2f> tempList;
			for (const auto item : tempHalfEdges) {
				tempList.push_back(Transform(item->origin->point));
			}

			sf::ConvexShape tempPolygon;
			tempPolygon.setPointCount(tempList.size());

			// Set the points of the polygon
			for (size_t j = 0; j < tempList.size(); j++) {
				tempPolygon.setPoint(j, tempList[j]);
			}

			int colorIndex = i % allColor.size();
			// Set the color and outline
			auto tempColor = allColor[colorIndex];
			tempPolygon.setFillColor(tempColor);
			tempPolygon.setOutlineThickness(0.5);
			tempPolygon.setOutlineColor(sf::Color::Blue);
			polygons.push_back(tempPolygon);

			// Create a vector to store text objects for each point
			int ptCount = 0;
			// Create text labels for each point
			for (const auto& point : tempList) {
				auto pt = pointList[ptCount];
				sf::Text label;

				std::stringstream ss;
				ss << std::fixed << std::setprecision(1) << "(" << pt.getX() << "," << pt.getY() << ")";

				sf::String sfStringAlt = ss.str();
				label.setString(sfStringAlt);

				// Set the font, size, and color of the text
				label.setFont(font);
				label.setCharacterSize(15);
				label.setFillColor(sf::Color::Red);

				// Position the text at the point with a slight offset
				label.setPosition(point.x + 5, point.y - 20);

				// Add the text object to the labels vector
				labels.push_back(label);
				ptCount++;
			}
		}
	}

#pragma region MasterPolygon


#pragma endregion

#pragma region SMFL window
	// Create a button using RectangleShape
	sf::RectangleShape button(sf::Vector2f(200.0f, 50.0f));
	button.setPosition(0.0f, 0.0f);  // Centered on the window
	button.setFillColor(sf::Color::Green);

	// Main loop
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		// Clear the window with black color
		window.clear(sf::Color::White);

		// Check for mouse button press
		if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
			sf::Vector2i mousePos = sf::Mouse::getPosition(window);  // Get mouse position relative to the window

			if (button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
				// Button was clicked, execute your code
				/*std::cout << "Button Pressed!" << std::endl;
				for (size_t i = 0; i < polygonTriangle.size(); i++) {
					window.draw(polygonTriangle[i]);
				}*/
				// Your code here
			}
		}
		else {
			// Draw the polygon
			for (auto polygon : polygons) {
				window.draw(polygon);
			}
		}

		// Draw the text labels
		for (const auto& label : labels) {
			window.draw(label);
		}

		// Display what was drawn
		window.display();
	}
#pragma endregion

	return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
