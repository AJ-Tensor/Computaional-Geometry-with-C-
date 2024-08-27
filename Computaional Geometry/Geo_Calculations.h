#pragma once
#include "Point.h"
#include "Vector.h"
#include "Conversion.h"
#include<SFML/Graphics.hpp>

namespace Tensor {
	double TriangleArea(Point& a, Point& b, Point& c)
	{
		auto vec1 = Vector(b - a);
		auto vec2 = Vector(c - a);
		return 0.5 * vec1.crossProduct(vec2).magnitude();
	}
	std::string CheckOrientation(Point& a, Point& b, Point& c)
	{
		auto vec1 = Vector(b - a);
		auto vec2 = Vector(c - a);
		auto vec1_Len = vec1.magnitude();
		auto vec2_Len = vec2.magnitude();
		auto resultVec = vec1.crossProduct(vec2);
		auto zCoord = resultVec.getZ();
		//cout<<zCoord<<endl;
		if (zCoord < 0) {
			return "Right";
		}
		else if (zCoord > 0) {
			return "Left";
		}
		else if (zCoord == 0)
		{
			auto dotProd = vec1.dotProduct(vec2);
			if (dotProd < 0)
			{
				return "Behind";
			}
			else if (dotProd > 0)
			{
				if (vec1_Len > vec2_Len) {
					return "Between";
				}
				else if (vec1_Len < vec2_Len) {
					return "Beyond";
				}
				else {
					return "Destination";
				}
			}
			else {
				return "Origin";
			}

		}
		return "";
	}

	bool Colinear(const Vector& vec1, const Vector& vec2) {
		return vec1.crossProduct(vec2).magnitude() == 0;
	}

	bool Colinear(const Point& pt1, const Point& pt2, const Point& pt3) {
		auto vec1 = Vector{ pt3 - pt1 };
		auto vec2 = Vector{ pt2 - pt1 };
		return Colinear(vec1, vec2);
	}

	bool Coplaner(const Vector& vec1, const Vector& vec2, const Vector& vec3) {
		auto cpVect = vec2.crossProduct(vec3);
		cpVect.print();
		auto dpResult = vec1.dotProduct(cpVect);
		cout << dpResult << endl;
		return dpResult == 0;
	}

	bool Coplaner(const Point& pt1, const Point& pt2, const Point& pt3, const Point& pt4) {
		auto vec1 = Vector{ pt2 - pt1 };
		auto vec2 = Vector{ pt3 - pt1 };
		auto vec3 = Vector{ pt4 - pt1 };
		return Coplaner(vec1, vec2, vec3);
	}

	int WindowHeight = 600;
	int WindowWidth = 800;
	int scale = 25;

	sf::Vector2f Transform(Point pt) {
		sf::Vector2f origin(WindowWidth*0.5, WindowHeight*0.5);
		return origin + sf::Vector2f(static_cast<float>(pt.getX() * scale), static_cast<float>(-pt.getY() * scale));
	}
}


