
#pragma once

#include "../Vector/Vector.h"

class Particula {

private:

    double radio;
    double masa;

    Vector3D posicion;
    Vector3D velocidad;

public:

    // ==========================================
    // CONSTRUCTOR
    // ==========================================

    Particula(double m, double r, Vector3D p, Vector3D v);


    // ==========================================
    // GETTERS
    // ==========================================

    double getMasa() const;
    double getRadio() const;

    Vector3D getPosicion() const;
    Vector3D getVelocidad() const;


    // ==========================================
    // SETTERS
    // ==========================================

    void setMasa(double m);
    void setRadio(double r);

    void setPosicion(Vector3D p);
    void setVelocidad(Vector3D v);


    // ==========================================
    // OPERACIONES
    // ==========================================

    void imprimir() const;

};
