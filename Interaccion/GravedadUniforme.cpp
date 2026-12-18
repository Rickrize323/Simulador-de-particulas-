
#include "GravedadUniforme.h"

// ==========================================
// CONSTRUCTOR
// ==========================================

GravedadUniforme::GravedadUniforme(const Vector3D& g)
    : gravedad(g) {}


// ==========================================
// ACUMULAR FUERZAS
// ==========================================

void GravedadUniforme::acumularFuerzas(
    double,
    const std::vector<Particula>& particulas,
    const std::vector<double>&,
    std::vector<Vector3D>& fuerzas
) const {

    // Recorremos todas las particulas
    for (std::size_t i = 0; i < particulas.size(); i++) {

        // F = m*g
        Vector3D fuerza = gravedad * particulas[i].getMasa();

        // Sumamos la fuerza al acumulador
        fuerzas[i] += fuerza;
    }

}
