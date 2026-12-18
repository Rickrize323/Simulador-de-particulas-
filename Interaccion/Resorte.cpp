#include "Resorte.h"

#include <cmath>

// =====================================================
// CONSTRUCTOR
// =====================================================

Resorte::Resorte(
    std::size_t i,
    std::size_t j,
    double constanteElastica,
    double longitudNatural,
    double coeficienteAmortiguamiento
)
    : indiceA(i),
      indiceB(j),
      k(constanteElastica),
      longitudNatural(longitudNatural),
      c(coeficienteAmortiguamiento)
{
}

// =====================================================
// ACUMULAR FUERZAS
// =====================================================

void Resorte::acumularFuerzas(
    double t,
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y,
    std::vector<Vector3D>& fuerzas
) const {

    if (indiceA >= particulas.size() ||
        indiceB >= particulas.size() ||
        indiceA >= fuerzas.size() ||
        indiceB >= fuerzas.size()) {
        return;
    }

    if (Y.size() < 6 * particulas.size()) {
        return;
    }

    // Posiciones de las particulas
    Vector3D posicionA(Y[6 * indiceA],
                       Y[6 * indiceA + 1],
                       Y[6 * indiceA + 2]);

    Vector3D posicionB(Y[6 * indiceB],
                       Y[6 * indiceB + 1],
                       Y[6 * indiceB + 2]);

    // Vector desde A hasta B
    double dx = posicionB.getX() - posicionA.getX();
    double dy = posicionB.getY() - posicionA.getY();
    double dz = posicionB.getZ() - posicionA.getZ();

    double longitud = std::sqrt(dx * dx + dy * dy + dz * dz);

    if (longitud < 1e-12) {
        return;
    }

    // Deformacion del resorte
    double deformacion = longitud - longitudNatural;

    // Vector unitario
    double ux = dx / longitud;
    double uy = dy / longitud;
    double uz = dz / longitud;

    // --- NUEVO: termino de amortiguamiento (Kelvin-Voigt) ---
    // Velocidades de A y B
    double vAx = Y[6 * indiceA + 3];
    double vAy = Y[6 * indiceA + 4];
    double vAz = Y[6 * indiceA + 5];

    double vBx = Y[6 * indiceB + 3];
    double vBy = Y[6 * indiceB + 4];
    double vBz = Y[6 * indiceB + 5];

    // Velocidad relativa proyectada sobre la direccion del resorte
    double vRel =
        (vBx - vAx) * ux +
        (vBy - vAy) * uy +
        (vBz - vAz) * uz;

    // Magnitud total: elastica + amortiguamiento
    double magnitud = k * deformacion + c * vRel;
    // --- FIN NUEVO ---

    // Fuerza sobre A: hacia B
    double fx = magnitud * ux;
    double fy = magnitud * uy;
    double fz = magnitud * uz;

    fuerzas[indiceA] = Vector3D(
        fuerzas[indiceA].getX() + fx,
        fuerzas[indiceA].getY() + fy,
        fuerzas[indiceA].getZ() + fz
    );

    // Fuerza sobre B: hacia A
    fuerzas[indiceB] = Vector3D(
        fuerzas[indiceB].getX() - fx,
        fuerzas[indiceB].getY() - fy,
        fuerzas[indiceB].getZ() - fz
    );
}

// =====================================================
// DATOS DEL RESORTE PARA LA ANIMACION
// =====================================================

bool Resorte::obtenerDatosResorte(DatosResorte& datos) const {

    datos.indiceA = indiceA;
    datos.indiceB = indiceB;
    datos.ancla = Vector3D(0.0, 0.0, 0.0);
    datos.k = k;
    datos.longitudNatural = longitudNatural;
    datos.tieneAncla = false;

    return true;
}

double Resorte::energiaPotencial(
    const std::vector<Particula>& particulas,
    const std::vector<double>& Y
) const {

    Vector3D posicionA(Y[6*indiceA], Y[6*indiceA+1], Y[6*indiceA+2]);
    Vector3D posicionB(Y[6*indiceB], Y[6*indiceB+1], Y[6*indiceB+2]);

    double dx = posicionB.getX() - posicionA.getX();
    double dy = posicionB.getY() - posicionA.getY();
    double dz = posicionB.getZ() - posicionA.getZ();

    double longitud = std::sqrt(dx*dx + dy*dy + dz*dz);
    double deformacion = longitud - longitudNatural;

    return 0.5 * k * deformacion * deformacion;
}