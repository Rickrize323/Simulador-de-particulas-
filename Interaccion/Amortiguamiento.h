
#pragma once

#include "Interaccion.h"

class Amortiguamiento : public Interaccion {

private:

    // Coeficiente de amortiguamiento
    double b;

public:

    // Constructor
    Amortiguamiento(double coeficiente);

    // Acumula las fuerzas de amortiguamiento
    void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const override;

};
