// ===== Euler.h =====
#pragma once

#include "Integrador.h"

class Euler : public Integrador {
public:
    vector<double> paso(
        double t,
        const vector<double>& y,
        double h,
        const Funcion& f
    ) const override;
};