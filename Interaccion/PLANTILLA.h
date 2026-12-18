#pragma once

#include "Interaccion.h"

class NuevaInteraccion : public Interaccion {

private:
    std::size_t indiceA;
    std::size_t indiceB;
    double parametro; // tu constante (k, G, c, etc.)

public:
    NuevaInteraccion(std::size_t i, std::size_t j, double parametro);

    void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const override;
};