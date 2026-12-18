
#include "Vector.h"

#include <cmath>
#include <stdexcept>
#include <ostream>

using namespace std;

// =====================================================
// IMPLEMENTACION VECTOR2D
// =====================================================

// Constructor
Vector2D::Vector2D(double x, double y)
    : componentes{x, y} {}


// Acceso a componentes

double Vector2D::getX() const {
    return componentes[0];
}

double Vector2D::getY() const {
    return componentes[1];
}

double& Vector2D::operator[](std::size_t i) {
    return componentes.at(i);
}

const double& Vector2D::operator[](std::size_t i) const {
    return componentes.at(i);
}


// Operadores aritmeticos

Vector2D Vector2D::operator+(const Vector2D& v) const {

    return Vector2D(
        componentes[0] + v[0],
        componentes[1] + v[1]
    );

}


Vector2D Vector2D::operator-(const Vector2D& v) const {

    return Vector2D(
        componentes[0] - v[0],
        componentes[1] - v[1]
    );

}


Vector2D Vector2D::operator*(double escalar) const {

    return Vector2D(
        componentes[0] * escalar,
        componentes[1] * escalar
    );

}


Vector2D Vector2D::operator/(double escalar) const {

    if(escalar == 0.0)
        throw std::invalid_argument("Division entre cero");

    return Vector2D(
        componentes[0] / escalar,
        componentes[1] / escalar
    );

}


// Operadores compuestos

Vector2D& Vector2D::operator+=(const Vector2D& v) {

    componentes[0] += v[0];
    componentes[1] += v[1];

    return *this;
}


Vector2D& Vector2D::operator-=(const Vector2D& v) {

    componentes[0] -= v[0];
    componentes[1] -= v[1];

    return *this;
}


Vector2D& Vector2D::operator*=(double escalar) {

    componentes[0] *= escalar;
    componentes[1] *= escalar;

    return *this;
}


Vector2D& Vector2D::operator/=(double escalar) {

    if(escalar == 0.0)
        throw std::invalid_argument("Division entre cero");

    componentes[0] /= escalar;
    componentes[1] /= escalar;

    return *this;
}


// Operaciones vectoriales

double Vector2D::productoPunto(const Vector2D& v) const {

    return componentes[0] * v[0] +
           componentes[1] * v[1];

}


double Vector2D::productoCruz(const Vector2D& v) const {

    return componentes[0] * v[1] -
           componentes[1] * v[0];

}


double Vector2D::normaCuadrada() const {

    return productoPunto(*this);

}


double Vector2D::norma() const {

    return std::sqrt(normaCuadrada());

}


Vector2D Vector2D::normalizado() const {

    double n = norma();

    if(n == 0.0)
        throw std::domain_error("No se puede normalizar el vector cero");

    return *this / n;

}


// Multiplicacion escalar por izquierda

Vector2D operator*(double escalar, const Vector2D& v) {

    return v * escalar;

}


// Impresion

std::ostream& operator<<(std::ostream& os, const Vector2D& v) {

    os << "(" << v[0] << ", " << v[1] << ")";

    return os;

}



// =====================================================
// IMPLEMENTACION VECTOR3D
// =====================================================

// Constructor

Vector3D::Vector3D(double x, double y, double z)
    : componentes{x, y, z} {}


// Acceso a componentes

double Vector3D::getX() const {
    return componentes[0];
}

double Vector3D::getY() const {
    return componentes[1];
}

double Vector3D::getZ() const {
    return componentes[2];
}

double& Vector3D::operator[](std::size_t i) {
    return componentes.at(i);
}

const double& Vector3D::operator[](std::size_t i) const {
    return componentes.at(i);
}


// Operadores aritmeticos

Vector3D Vector3D::operator+(const Vector3D& v) const {

    return Vector3D(
        componentes[0] + v[0],
        componentes[1] + v[1],
        componentes[2] + v[2]
    );

}


Vector3D Vector3D::operator-(const Vector3D& v) const {

    return Vector3D(
        componentes[0] - v[0],
        componentes[1] - v[1],
        componentes[2] - v[2]
    );

}


Vector3D Vector3D::operator*(double escalar) const {

    return Vector3D(
        componentes[0] * escalar,
        componentes[1] * escalar,
        componentes[2] * escalar
    );

}


Vector3D Vector3D::operator/(double escalar) const {

    if(escalar == 0.0)
        throw std::invalid_argument("Division entre cero");

    return Vector3D(
        componentes[0] / escalar,
        componentes[1] / escalar,
        componentes[2] / escalar
    );

}


// Operadores compuestos

Vector3D& Vector3D::operator+=(const Vector3D& v) {

    componentes[0] += v[0];
    componentes[1] += v[1];
    componentes[2] += v[2];

    return *this;
}


Vector3D& Vector3D::operator-=(const Vector3D& v) {

    componentes[0] -= v[0];
    componentes[1] -= v[1];
    componentes[2] -= v[2];

    return *this;
}


Vector3D& Vector3D::operator*=(double escalar) {

    componentes[0] *= escalar;
    componentes[1] *= escalar;
    componentes[2] *= escalar;

    return *this;
}


Vector3D& Vector3D::operator/=(double escalar) {

    if(escalar == 0.0)
        throw std::invalid_argument("Division entre cero");

    componentes[0] /= escalar;
    componentes[1] /= escalar;
    componentes[2] /= escalar;

    return *this;
}


// Operaciones vectoriales

double Vector3D::productoPunto(const Vector3D& v) const {

    return componentes[0] * v[0] +
           componentes[1] * v[1] +
           componentes[2] * v[2];

}


Vector3D Vector3D::productoCruz(const Vector3D& v) const {

    return Vector3D(

        componentes[1] * v[2] - componentes[2] * v[1],

        componentes[2] * v[0] - componentes[0] * v[2],

        componentes[0] * v[1] - componentes[1] * v[0]

    );

}


double Vector3D::normaCuadrada() const {

    return productoPunto(*this);

}


double Vector3D::norma() const {

    return std::sqrt(normaCuadrada());

}


Vector3D Vector3D::normalizado() const {

    double n = norma();

    if(n == 0.0)
        throw std::domain_error("No se puede normalizar el vector cero");

    return *this / n;

}


// Multiplicacion escalar por izquierda

Vector3D operator*(double escalar, const Vector3D& v) {

    return v * escalar;

}


// Impresion

std::ostream& operator<<(std::ostream& os, const Vector3D& v) {

    os << "(" << v[0] << ", " << v[1] << ", " << v[2] << ")";

    return os;

}
