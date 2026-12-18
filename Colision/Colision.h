
#pragma once

#include "../Particulas/Particula.h"
#include <vector>
#include <cstddef>

class Colision {

public:

    // Detectar y resolver todas las colisiones
    static void resolverTodas(
        const std::vector<Particula>& particulas,
        std::vector<double>& Y,
        double restitucion = 1.0
    );

private:

    // Resolver la colision entre dos particulas
    static void resolverPar(
        const std::vector<Particula>& particulas,
        std::vector<double>& Y,
        std::size_t indiceA,
        std::size_t indiceB,
        double restitucion
    );

};
