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

using namespace std;
using namespace Tensor;

int main() {

	// Create a window
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Line Plot with Center Origin");

	// Center of the window
	sf::Vector2f origin(/*window.getSize().x / 2.0f*/0, window.getSize().y /*/ 2.0f*/);


	Point pPt1(1, 1, 0);
	Point pPt2(2, 2, 0);

	Point sPt1(1, 5, 0);
	Point sPt2(2, 4, 0);

	sf::Vertex line[] =
	{
		sf::Vertex(origin + Transform(pPt1)),
		sf::Vertex(origin + Transform(pPt2)),
		sf::Vertex(origin + Transform(sPt1)),
		sf::Vertex(origin + Transform(sPt2)),

		/*sf::Vertex(center + Transform(sPt1)),
		sf::Vertex(center + Transform(sPt2)),*/
		//sf::Vertex(center + sf::Vector2f(0, 0)),  // Point at (-100, -100) relative to center
		//sf::Vertex(center + sf::Vector2f(0, 100))     // Point at (100, 100) relative to center
	};


	// Main loop
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		// Clear the window with a black color
		window.clear(sf::Color::Black);

		// Draw the line
		window.draw(line, 4, sf::LineStrip);

		// Display the contents of the window
		window.display();
	}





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
