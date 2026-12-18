
#include "Particula.h"

#include <iostream>
#include <stdexcept>

using namespace std;


// ==========================================
// CONSTRUCTOR
// ==========================================
        
Particula::Particula(double m, double r, Vector3D p, Vector3D v)
    : masa(m), radio(r), posicion(p), velocidad(v) {

    if (m <= 0)
        throw invalid_argument("La masa debe ser positiva");

    if (r < 0)
        throw invalid_argument("El radio no puede ser negativo");

}


// ==========================================
// GETTERS
// ==========================================

double Particula::getMasa() const {
    return masa;
}

double Particula::getRadio() const {
    return radio;
}

Vector3D Particula::getPosicion() const {
    return posicion;
}

Vector3D Particula::getVelocidad() const {
    return velocidad;
}


// ==========================================
// SETTERS
// ==========================================

void Particula::setMasa(double m) {

    if (m <= 0)
        throw invalid_argument("La masa debe ser positiva");

    masa = m;
}

void Particula::setRadio(double r) {

    if (r < 0)
        throw invalid_argument("El radio no puede ser negativo");

    radio = r;
}

void Particula::setPosicion(Vector3D p) {
    posicion = p;
}

void Particula::setVelocidad(Vector3D v) {
    velocidad = v;
}


// ==========================================
// IMPRESION
// ==========================================

void Particula::imprimir() const {

    cout << "Masa: " << masa << endl;
    cout << "Radio: " << radio << endl;

    cout << "Posicion: " << posicion << endl;
    cout << "Velocidad: " << velocidad << endl;

}
