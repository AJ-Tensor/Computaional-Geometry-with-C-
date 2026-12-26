#include "Point.h"
#include <iostream>
#include <iomanip>
#include <cmath>


namespace Tensor {
	/// No argument constructor
	Point::Point() : Point(0, 0, 0) {}
	/// Copy constructor
	Point::Point(const Point& other) : Point(other.X, other.Y, other.Z) {}
	/// Three argument constructor
	Point::Point(double x, double y, double z) : X{ x }, Y{ y }, Z{ z } {}
	/// Two argument constructor
	Point::Point(double x, double y) : Point{ x, y, 0 } {}
	/// Destructor
	Point::~Point() {}


	std::ostream& operator<<(std::ostream& os, const Point& pt)  // Friend function definition
	{
		os << "Point: (" << pt.getX() << ", " << pt.getY() << ", " << pt.getZ() << ")";
		return os;
	}

	Point Point::operator-(const Point& other) const {
		Point result(this->X - other.X, this->Y - other.Y, this->Z - other.Z);
		return result;
	}

	Point Point::operator+(const Point& other) const {
		Point result(this->X + other.X, this->Y + other.Y, this->Z + other.Z);
		return result;
	}
	bool Point::operator==(const Point& other) const {
		return this->getX() == other.getX() && this->getY() == other.getY() && this->getZ() == other.getZ();
	}

	void Point::print() {
		cout << "Printing Point " << "( " << getX() << ", " << getY() << ", " << getZ() << " )" << endl;
	}
}
