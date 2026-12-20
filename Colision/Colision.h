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

    // Piso horizontal en z = zPiso (las particulas no pueden bajar de el)
    static void resolverPiso(
        const std::vector<Particula>& particulas,
        std::vector<double>& Y,
        double zPiso,
        double restitucion
    );

        // Plano n.r = d (n unitaria, apunta hacia el interior)
    static void resolverPlano(
        const std::vector<Particula>& particulas,
        std::vector<double>& Y,
        double nx, double ny, double nz, double d,
        double restitucion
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