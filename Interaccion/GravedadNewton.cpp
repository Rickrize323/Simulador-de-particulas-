
#include "GravedadNewton.h"

#include <cmath>
#include <stdexcept>

// ==========================================
// CONSTRUCTOR
// ==========================================

GravedadNewton::GravedadNewton(double constanteGravitacional)
    : G(constanteGravitacional) {

    if (G < 0.0) {
        throw std::invalid_argument(
            "La constante gravitacional no puede ser negativa."
        );
    }
}


// ==========================================
// ACUMULAR FUERZAS
// ==========================================

void GravedadNewton::acumularFuerzas(
    double,
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y,
    std::vector<Vector3D>& fuerzas
) const {

    // Recorremos todos los pares de particulas
    for (std::size_t i = 0; i < particulas.size(); i++) {

        for (std::size_t j = i + 1; j < particulas.size(); j++) {

            // Posicion de la particula i
            Vector3D ri(
                Y[6*i],
                Y[6*i + 1],
                Y[6*i + 2]
            );

            // Posicion de la particula j
            Vector3D rj(
                Y[6*j],
                Y[6*j + 1],
                Y[6*j + 2]
            );

            // Vector desde i hasta j
            Vector3D desplazamiento = rj - ri;

            // Distancia al cuadrado
            double r2 = desplazamiento.normaCuadrada();

            // Evitar division entre cero
            if (r2 < 1e-24) {
                continue;
            }

            // Distancia
            double r = std::sqrt(r2);

            // Masas
            double mi = particulas[i].getMasa();
            double mj = particulas[j].getMasa();

            // F = G*mi*mj/r^3 * desplazamiento
            Vector3D fuerza = desplazamiento *
                (G * mi * mj / (r2 * r));

            // Tercera ley de Newton
            fuerzas[i] += fuerza;
            fuerzas[j] -= fuerza;
        }
    }
}

double GravedadNewton::energiaPotencial(
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y
) const {

    double U = 0.0;

    for (std::size_t i = 0; i < particulas.size(); i++) {
        for (std::size_t j = i + 1; j < particulas.size(); j++) {

            Vector3D ri(Y[6*i], Y[6*i+1], Y[6*i+2]);
            Vector3D rj(Y[6*j], Y[6*j+1], Y[6*j+2]);

            double r2 = (rj - ri).normaCuadrada();
            if (r2 < 1e-24) continue;

            double r = std::sqrt(r2);
            double mi = particulas[i].getMasa();
            double mj = particulas[j].getMasa();

            U += -G * mi * mj / r;
        }
    }

    return U;
}
