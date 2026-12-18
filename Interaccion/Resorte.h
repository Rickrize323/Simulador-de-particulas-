#pragma once

#include "Interaccion.h"

#include <cstddef>

class Resorte : public Interaccion {

private:

    std::size_t indiceA;
    std::size_t indiceB;

    double k;
    double longitudNatural;
    double c; // coeficiente de amortiguamiento (0 = sin perdida de energia)

public:

    Resorte(
        std::size_t i,
        std::size_t j,
        double constanteElastica,
        double longitudNatural,
        double coeficienteAmortiguamiento = 0.0
    );

    void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const override;

    bool obtenerDatosResorte(DatosResorte& datos) const override;

    double energiaPotencial(
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y
    ) const override;

};