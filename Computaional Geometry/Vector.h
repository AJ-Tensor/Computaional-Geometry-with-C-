#pragma once
#include "Point.h"

using namespace std;
namespace Tensor
{
    class Vector :public Point
    {
        friend std::ostream& operator<<(std::ostream& os, const Vector& vec);  // Friend function declaration
    public:
        Vector();
        Vector(const Vector& other);
        Vector(const Point& other);
        Vector(double x, double y, double z);
        Vector(double x, double y);
        ~Vector();

        bool operator==(const Vector&) const;
        bool operator!=(const Vector&) const;
        bool operator<(const Vector&) const;
        bool operator>(const Vector&) const;

        //        Vector operator+(const Vector &) const;
        Vector operator-(const Vector&) const;
        Vector operator*(double scalar) const;

        void initialize(double val);
        double magnitude() const;
        void normalized();
        Vector GetNormal() const;
        void print() const;
        double dotProduct(const Vector& other) const;
        Vector crossProduct(const Vector& other) const;
        double GetAngleBetween(const Vector& vec) const;
    };

}

