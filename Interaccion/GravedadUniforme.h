
#pragma once

#include "Interaccion.h"

class GravedadUniforme : public Interaccion {

private:

    // Vector de aceleracion gravitacional
    Vector3D gravedad;

public:

    // Constructor
    GravedadUniforme(const Vector3D& g);

    // Acumula la fuerza gravitacional sobre cada particula
    void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const override;

};
