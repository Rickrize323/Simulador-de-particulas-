#include "ResorteAncla.h"

#include <cmath>

// =====================================================
// CONSTRUCTOR
// =====================================================

ResorteAncla::ResorteAncla(
    std::size_t indice,
    const Vector3D& ancla,
    double constanteElastica,
    double longitudNatural,
    double coeficienteAmortiguamiento
)
    : indice(indice),
      ancla(ancla),
      k(constanteElastica),
      longitudNatural(longitudNatural),
      c(coeficienteAmortiguamiento)
{
}

// =====================================================
// ACUMULAR FUERZAS
// =====================================================

void ResorteAncla::acumularFuerzas(
    double t,
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y,
    std::vector<Vector3D>& fuerzas
) const {

    if (indice >= particulas.size() ||
        indice >= fuerzas.size()) {
        return;
    }

    if (Y.size() < 6 * particulas.size()) {
        return;
    }

    // Posicion de la particula
    Vector3D posicion(
        Y[6 * indice],
        Y[6 * indice + 1],
        Y[6 * indice + 2]
    );

    // Vector desde la particula hasta el ancla
    double dx = ancla.getX() - posicion.getX();
    double dy = ancla.getY() - posicion.getY();
    double dz = ancla.getZ() - posicion.getZ();

    double longitud = std::sqrt(dx * dx + dy * dy + dz * dz);

    if (longitud < 1e-12) {
        return;
    }

    // Deformacion del resorte
    double deformacion = longitud - longitudNatural;

    // Vector unitario hacia el ancla
    double ux = dx / longitud;
    double uy = dy / longitud;
    double uz = dz / longitud;

    // --- NUEVO: termino de amortiguamiento ---
    double vx = Y[6 * indice + 3];
    double vy = Y[6 * indice + 4];
    double vz = Y[6 * indice + 5];

    // El ancla no se mueve, asi que la velocidad relativa
    // proyectada es -(u . v)
    double vRel = -(ux * vx + uy * vy + uz * vz);

    double magnitud = k * deformacion + c * vRel;
    // --- FIN NUEVO ---

    // Fuerza sobre la particula
    double fx = magnitud * ux;
    double fy = magnitud * uy;
    double fz = magnitud * uz;

    fuerzas[indice] = Vector3D(
        fuerzas[indice].getX() + fx,
        fuerzas[indice].getY() + fy,
        fuerzas[indice].getZ() + fz
    );
}

// =====================================================
// DATOS DEL RESORTE PARA LA ANIMACION
// =====================================================

bool ResorteAncla::obtenerDatosResorte(DatosResorte& datos) const {

    datos.indiceA = indice;
    datos.indiceB = indice;
    datos.ancla = ancla;
    datos.k = k;
    datos.longitudNatural = longitudNatural;
    datos.tieneAncla = true;

    return true;
}