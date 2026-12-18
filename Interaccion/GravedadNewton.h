
#pragma once

#include "Interaccion.h"

class GravedadNewton : public Interaccion {

private:

    // Constante gravitacional
    double G;

public:

    // Constructor
    GravedadNewton(double constanteGravitacional);

    // Acumula las fuerzas gravitacionales
    void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const override;

    double energiaPotencial(
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y
) const override;

};
