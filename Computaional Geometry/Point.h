#pragma once
#include <iostream>

using namespace std;

namespace Tensor {
    class Point {
        friend std::ostream& operator<<(std::ostream& os, const Point& pt);  // Friend function declaration
    protected:
        double X, Y, Z;
    public:
        Point();
        Point(const Point& other);
        Point(double _x, double _y, double _z);
        Point(double _x, double _y);
        ~Point();

        // Getters
        double getX() const { return X; }
        double getY() const { return Y; }
        double getZ() const { return Z; }

        // Setters
        void setX(double x) { this->X = x; }
        void setY(double y) { this->Y = y; }
        void setZ(double z) { this->Z = z; }

        Point operator-(const Point& other) const;
        Point operator+(const Point& other) const;
        bool operator==(const Point& other) const;
        void print();
    };
}
