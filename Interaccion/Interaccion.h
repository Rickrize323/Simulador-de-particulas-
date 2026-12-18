#pragma once

#include "../Particulas/Particula.h"

#include <vector>
#include <cstddef>

// =====================================================
// DATOS PARA REPRESENTAR UN RESORTE
// =====================================================

struct DatosResorte {

    std::size_t indiceA;
    std::size_t indiceB;

    Vector3D ancla;

    double k;
    double longitudNatural;

    bool tieneAncla;
};

// =====================================================
// CLASE BASE INTERACCION
// =====================================================

class Interaccion {

public:

    virtual void acumularFuerzas(
        double t,
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y,
        std::vector<Vector3D>& fuerzas
    ) const = 0;

    // Permite consultar si la interaccion es un resorte.
    // Las demas interacciones devuelven false.

    virtual bool obtenerDatosResorte(
        DatosResorte& datos
    ) const {
        return false;
    }
    
    virtual double energiaPotencial(
        const std::vector<Particula>& particulas,
        const std::vector<double>& Y
    ) const {
        return 0.0; // por defecto; las interacciones conservativas lo sobreescriben
    }

    virtual ~Interaccion() = default;

};
