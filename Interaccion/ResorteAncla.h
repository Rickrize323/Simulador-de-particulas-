#pragma once

#include "Interaccion.h"

#include <cstddef>

class ResorteAncla : public Interaccion {

private:

    std::size_t indice;

    Vector3D ancla;

    double k;
    double longitudNatural;
    double c; // coeficiente de amortiguamiento (0 = sin perdida de energia)

public:

    ResorteAncla(
        std::size_t indice,
        const Vector3D& ancla,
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

};