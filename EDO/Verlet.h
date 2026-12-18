// ===== Verlet.h =====
#pragma once

#include "Integrador.h"

// Velocity Verlet: valido para y = [x1,v1,x2,v2,...] (bloques de
// 6: 3 posicion + 3 velocidad por particula), y solo si la
// aceleracion depende unicamente de la posicion (no de v) —
// se cumple con GravedadNewton. Es simplectico: conserva mejor
// la energia en orbitas largas que RK4/Euler.
class Verlet : public Integrador {
public:
    vector<double> paso(
        double t,
        const vector<double>& y,
        double h,
        const Funcion& f
    ) const override;
};