
#pragma once

#include <array>
#include <cstddef>
#include <iosfwd>

// =====================================================
// CLASE VECTOR2D
// =====================================================

class Vector2D {

private:

    std::array<double, 2> componentes;

public:

    // Constructor
    Vector2D(double x = 0.0, double y = 0.0);

    // Acceso a componentes
    double getX() const;
    double getY() const;

    double& operator[](std::size_t i);
    const double& operator[](std::size_t i) const;

    // Operadores aritmeticos
    Vector2D operator+(const Vector2D& v) const;
    Vector2D operator-(const Vector2D& v) const;
    Vector2D operator*(double escalar) const;
    Vector2D operator/(double escalar) const;

    Vector2D& operator+=(const Vector2D& v);
    Vector2D& operator-=(const Vector2D& v);
    Vector2D& operator*=(double escalar);
    Vector2D& operator/=(double escalar);

    // Operaciones vectoriales
    double productoPunto(const Vector2D& v) const;
    double productoCruz(const Vector2D& v) const;

    double normaCuadrada() const;
    double norma() const;

    Vector2D normalizado() const;

    // Multiplicacion escalar por izquierda
    friend Vector2D operator*(double escalar, const Vector2D& v);

    // Impresion
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& v);

};


// =====================================================
// CLASE VECTOR3D
// =====================================================

class Vector3D {

private:

    std::array<double, 3> componentes;

public:

    // Constructor
    Vector3D(double x = 0.0, double y = 0.0, double z = 0.0);

    // Acceso a componentes
    double getX() const;
    double getY() const;
    double getZ() const;

    double& operator[](std::size_t i);
    const double& operator[](std::size_t i) const;

    // Operadores aritmeticos
    Vector3D operator+(const Vector3D& v) const;
    Vector3D operator-(const Vector3D& v) const;
    Vector3D operator*(double escalar) const;
    Vector3D operator/(double escalar) const;

    Vector3D& operator+=(const Vector3D& v);
    Vector3D& operator-=(const Vector3D& v);
    Vector3D& operator*=(double escalar);
    Vector3D& operator/=(double escalar);

    // Operaciones vectoriales
    double productoPunto(const Vector3D& v) const;
    Vector3D productoCruz(const Vector3D& v) const;

    double normaCuadrada() const;
    double norma() const;

    Vector3D normalizado() const;

    // Multiplicacion escalar por izquierda
    friend Vector3D operator*(double escalar, const Vector3D& v);

    // Impresion
    friend std::ostream& operator<<(std::ostream& os, const Vector3D& v);

};
