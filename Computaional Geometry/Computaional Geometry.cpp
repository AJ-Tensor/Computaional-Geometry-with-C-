// Computaional Geometry.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <algorithm>
#include "Vector.h"
#include "Point.h"
#include "Line.h"
#include "Plane.h"
#include "Geo_Calculations.h"
#include "LineSegment.h"
#include "Conversion.h"
#include "Distance.h"
#include "Projection.h"
#include "Parallal.h"
#include "Intersection.h"
#include <string>
#include<SFML/Graphics.hpp>
#include "Polygon.h"
#include "DCEL.h"
#include <sstream>
#include <iomanip>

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
	Point B(11, 7);
	Point C(12, 13);
	Point D(4, 9);
	std::vector<Point> pointList{ A,B,C,D };
	Polygon myPolygon{ pointList };

#pragma region DCEL Polygon
	vector<DCEL_Vertex> vertexList;
	for (size_t i = 0; i < pointList.size(); i++) {
		DCEL_Vertex tempVertex{ pointList[i],nullptr };
		vertexList.push_back(tempVertex);
	}

	vector<DCEL_HalfEdge*> halfEdges;

	for (size_t i = 0; i < vertexList.size(); i++) {

		int nextInd = (i + 1) % vertexList.size();
		auto v1 = &vertexList[i];
		auto v2 = &vertexList[nextInd];

		DCEL_HalfEdge* e1 = new DCEL_HalfEdge(v1);
		DCEL_HalfEdge* e2 = new DCEL_HalfEdge(v2);

		e1->twin = e2;
		e2->twin = e1;

		if (v1->edge == nullptr) v1->edge = e1;
		//if (v2->edge == nullptr) v2->edge = e2;

		halfEdges.push_back(e1);
		halfEdges.push_back(e2);
	}

	std::cout << "Edges!" << std::endl;
	for (size_t i = 0; i < halfEdges.size(); i++) {
		cout << halfEdges[i] << endl;
	}
	std::cout << "Vertex!" << std::endl;

	for (size_t i = 0; i < vertexList.size(); i++) {
		cout << vertexList[i].edge << endl;
	}

	std::cout << "End!" << std::endl;











	//std::vector<DCEL_Vertex> vertexList;
	//for (const auto& point : pointList) {
	//	vertexList.push_back({ point, nullptr });
	//	std::cout << vertexList.back() << endl;
	//}

	//std::vector<DCEL_HalfEdge> halfEdges;
	//for (size_t i = 0; i < vertexList.size(); i++) {
	//	size_t nextIdx = (i + 1) % vertexList.size(); // Wrap around
	//	//createEdge(&vertexList[i], &vertexList[nextIdx], halfEdges);

	//	halfEdges.emplace_back(); // e1: v1 -> v2
	//	halfEdges.emplace_back(); // e2: v2 -> v1 (twin)

	//	DCEL_HalfEdge* e1 = &halfEdges[halfEdges.size() - 2];
	//	DCEL_HalfEdge* e2 = &halfEdges[halfEdges.size() - 1];

	//	// Set up e1 and e2 as twins and assign origin vertices
	//	e1->origin = &vertexList[i];
	//	e2->origin = &vertexList[nextIdx];

	//	e1->twin = e2;  // e1's twin is e2
	//	e2->twin = e1;  // e2's twin is e1

	//	// Update the vertex pointers to point to these half-edges
	//	if (!vertexList[i].edge) vertexList[i].edge = e1;
	//	if (!vertexList[nextIdx].edge) vertexList[nextIdx].edge = e2;
	//	/*cout << *e1 << endl;
	//	cout << *e2 << endl;*/
	//}
	//for (size_t i = 0; i < halfEdges.size(); i++) {
	//	cout << halfEdges[i] << endl;
	//}


	//DCEL_Face polygonFace;
	//for (size_t i = 0; i < halfEdges.size(); i += 2) {
	//	size_t nextIdx = (i + 2) % halfEdges.size();  // Wrap around

	//	halfEdges[i].next = &halfEdges[nextIdx];      // Link to next in the loop
	//	halfEdges[nextIdx].prev = &halfEdges[i];      // Link to prev

	//	// Assign face to half-edges
	//	halfEdges[i].incidentFace = &polygonFace;
	//	halfEdges[nextIdx].incidentFace = &polygonFace;
	//}
	//polygonFace.edge = &halfEdges[0];  // Set face edge
	std::cout << "DCEL created!" << std::endl;
#pragma endregion

	//auto triangles = myPolygon.PolygonTriangulization();

	vector<sf::Color> allColor{ sf::Color::Black,sf::Color::Blue ,sf::Color::Red ,sf::Color::Green ,sf::Color::Magenta ,sf::Color::Cyan,sf::Color::Yellow };
	int colorIndex = 0;

#pragma region MasterPolygon

	vector<sf::Vector2f> allPoints;
	for (int i = 0; i < pointList.size(); i++) {
		allPoints.push_back(Transform(pointList[i]));
	}
	// Create a convex shape (polygon) with the number of points
	sf::ConvexShape masterPolygon;
	masterPolygon.setPointCount(allPoints.size());

	// Set the points of the polygon
	for (size_t i = 0; i < allPoints.size(); ++i) {
		masterPolygon.setPoint(i, allPoints[i]);
	}

	// Set the color and outline
	masterPolygon.setFillColor(sf::Color::Green);
	masterPolygon.setOutlineThickness(0.5);
	masterPolygon.setOutlineColor(sf::Color::Blue);

	//// Load a font for the text
	sf::Font font;
	if (!font.loadFromFile("arial.ttf")) {
		return -1; // Handle error if the font file is not found
	}
	// Create a vector to store text objects for each point
	std::vector<sf::Text> labels;

	int ptCount = 0;
	// Create text labels for each point
	for (const auto& point : allPoints) {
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
#pragma endregion

	//#pragma region TriangleRegion
	//	vector<sf::ConvexShape> polygonTriangle;
	//
	//	for (size_t a = 0; a < triangles.size(); a++)
	//	{
	//		sf::ConvexShape tempPlgn;
	//		auto current = triangles[a];
	//		auto pts = current.TrianglePoints;
	//
	//		vector<sf::Vector2f> tempPts;
	//		for (int j = 0; j < pts.size(); j++) {
	//			tempPts.push_back(Transform(pts[j]));
	//		}
	//		// Create a convex shape (polygon) with the number of points
	//		tempPlgn.setPointCount(tempPts.size());
	//
	//		// Set the points of the polygon
	//		for (size_t i = 0; i < tempPts.size(); ++i) {
	//			tempPlgn.setPoint(i, tempPts[i]);
	//		}
	//
	//		// Set the color and outline
	//		colorIndex = a % allColor.size();
	//		sf::Color tempColor = allColor[colorIndex];
	//		tempPlgn.setFillColor(tempColor);
	//		tempPlgn.setOutlineThickness(0.5);
	//
	//		tempPlgn.setOutlineColor(allColor[0]);
	//		polygonTriangle.push_back(tempPlgn);
	//	}
	//#pragma endregion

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
			window.draw(masterPolygon);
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
