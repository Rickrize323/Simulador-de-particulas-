// ===== RK4.h =====
#pragma once

#include "Integrador.h"

class RK4 : public Integrador {
public:
    vector<double> paso(
        double t,
        const vector<double>& y,
        double h,
        const Funcion& f
    ) const override;
};