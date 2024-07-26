#include "Vector.h"
#include "Point.h"
#include <math.h>
#include "Conversion.h"
#include <iomanip>

namespace Tensor {

    Vector::Vector() :Point() {}
    Vector::Vector(const Vector& other) :Point(other.X, other.Y, other.Z) {}
    Vector::Vector(const Point& other) :Point(other.getX(), other.getY(), other.getZ()) {}
    Vector::Vector(double x, double y, double z) :Point(x, y, z) {}
    Vector::Vector(double x, double y) :Point(x, y) {}
    Vector::~Vector() {}

    std::ostream& operator<<(std::ostream& os, const Vector& vec)  // Friend function definition
    {
        os << "Vector(" << vec.getX() << ", " << vec.getY() << ", " << vec.getZ() << ")";
        return os;
    }



    ///Equal check operator
    bool Vector::operator==(const Vector& rhs) const
    {
        return isEqual(this->X, rhs.X) && isEqual(this->Y, rhs.Y) && isEqual(this->Z, rhs.Z);
    }

    ///NotEqual check operator
    bool Vector::operator!=(const Vector& rhs)const
    {
        return !(*this == rhs);
    }

    //    ///Addition operator
    //    Vector Vector::operator+(const Vector &rhs)const
    //    {
    //        Vector resultVector{this->X+rhs.X, this->Y+rhs.Y, this->Z+rhs.Z};
    //        return resultVector;
    //    }

        ///Subs operator
    Vector Vector::operator-(const Vector& rhs)const
    {
        Vector resultVector{ this->X - rhs.X, this->Y - rhs.Y, this->Z - rhs.Z };
        return resultVector;
    }

    ///scalar multiply operator
    Vector Vector::operator*(double scalar) const
    {
        Vector resultVector{ this->X * scalar, this->Y * scalar, this->Z * scalar };
        return resultVector;
    }

    ///Methods
    void Vector::initialize(double val) {
        this->X = this->Y = this->Z = val;
    }

    double Vector::magnitude() const {
        double value = 0;
        value = pow(this->X, 2.0) + pow(this->Y, 2.0) + pow(this->Z, 2.0);
        return sqrt(value);
    }

    void Vector::normalized() {
        auto magnitude = this->magnitude();
        this->X = this->X / magnitude;
        this->Y = this->Y / magnitude;
        this->Z = this->Z / magnitude;
    }

    Vector Vector::GetNormal() const {
        Vector normal = Vector{ *this };
        normal.normalized();
        return normal;
    }

    void Vector::print() const {
        cout << "Printing Vector " << "( " << getX() << ", " << getY() << ", " << getZ() << " )" << endl;
    }

    double Vector::dotProduct(const Vector& other) const {
        return this->X * other.X + this->Y * other.Y + this->Z * other.Z;
    }

    Vector Vector::crossProduct(const Vector& other) const {
        double x = this->Y * other.Z - other.Y * this->Z;
        double y = other.X * this->Z - this->X * other.Z;
        double z = this->X * other.Y - other.X * this->Y;
        return Vector(x, y, z);
    }

    double Vector::GetAngleBetween(const Vector& vec) const {
        auto mag1 = (*this).magnitude();
        auto mag2 = vec.magnitude();

        auto abs_dp = (*this).dotProduct(vec);
        auto theta = acos(abs_dp / (mag1 * mag2));
        return theta;
    }
}

