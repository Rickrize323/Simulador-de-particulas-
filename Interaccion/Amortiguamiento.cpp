
#include "Amortiguamiento.h"

#include <stdexcept>

// ==========================================
// CONSTRUCTOR
// ==========================================

Amortiguamiento::Amortiguamiento(double coeficiente)
    : b(coeficiente) {

    if (b < 0.0) {
        throw std::invalid_argument(
            "El coeficiente de amortiguamiento no puede ser negativo."
        );
    }
}


// ==========================================
// ACUMULAR FUERZAS
// ==========================================

void Amortiguamiento::acumularFuerzas(
    double,
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y,
    std::vector<Vector3D>& fuerzas
) const {

    // Recorremos todas las particulas
    for (std::size_t i = 0; i < particulas.size(); i++) {

        // Recuperamos la velocidad desde el estado Y
        Vector3D velocidad(
            Y[6*i + 3],
            Y[6*i + 4],
            Y[6*i + 5]
        );

        // F = -b*v
        Vector3D fuerza = velocidad * (-b);

        // Acumulamos la fuerza
        fuerzas[i] += fuerza;
    }

}
