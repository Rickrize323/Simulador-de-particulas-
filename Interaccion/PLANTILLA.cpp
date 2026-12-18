#include "PLANTILLA.h"
#include <cmath>

NuevaInteraccion::NuevaInteraccion(std::size_t i, std::size_t j, double parametro)
    : indiceA(i), indiceB(j), parametro(parametro)
{
}

void NuevaInteraccion::acumularFuerzas(
    double t,
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y,
    std::vector<Vector3D>& fuerzas
) const {

    Vector3D posA(Y[6*indiceA], Y[6*indiceA+1], Y[6*indiceA+2]);
    Vector3D posB(Y[6*indiceB], Y[6*indiceB+1], Y[6*indiceB+2]);

    // aqui va TU ecuacion diferencial/fuerza
    //Vector3D fuerza = /* ... */;

    fuerzas[indiceA] += fuerza;
    fuerzas[indiceB] -= fuerza;
}