
#include "Colision.h"

#include <cmath>
#include <algorithm>
#include <stdexcept>

// ==========================================
// RESOLVER TODAS LAS COLISIONES
// ==========================================

void Colision::resolverTodas(
    const std::vector<Particula>& particulas,
    std::vector<double>& Y,
    double restitucion
) {

    std::size_t N = particulas.size();

    if (Y.size() != 6 * N) {
        throw std::invalid_argument(
            "El vector de estado no tiene tamano 6N."
        );
    }

    if (restitucion < 0.0 || restitucion > 1.0) {
        throw std::invalid_argument(
            "La restitucion debe estar entre 0 y 1."
        );
    }

    // Revisar todos los pares de particulas
    for (std::size_t i = 0; i < N; i++) {

        for (std::size_t j = i + 1; j < N; j++) {

            resolverPar(
                particulas,
                Y,
                i,
                j,
                restitucion
            );

        }
    }
}


// ==========================================
// RESOLVER COLISION ENTRE DOS PARTICULAS
// ==========================================

void Colision::resolverPar(
    const std::vector<Particula>& particulas,
    std::vector<double>& Y,
    std::size_t indiceA,
    std::size_t indiceB,
    double restitucion
) {

    // Masas
    double masaA = particulas[indiceA].getMasa();
    double masaB = particulas[indiceB].getMasa();

    // Radios
    double radioA = particulas[indiceA].getRadio();
    double radioB = particulas[indiceB].getRadio();

    if (masaA <= 0.0 || masaB <= 0.0 ||
        radioA < 0.0 || radioB < 0.0) {

        throw std::invalid_argument(
            "Masa o radio invalido."
        );
    }

    // ======================================
    // POSICIONES
    // ======================================

    Vector3D posicionA(
        Y[6*indiceA],
        Y[6*indiceA + 1],
        Y[6*indiceA + 2]
    );

    Vector3D posicionB(
        Y[6*indiceB],
        Y[6*indiceB + 1],
        Y[6*indiceB + 2]
    );

    // Vector desde A hasta B
    Vector3D desplazamiento = posicionB - posicionA;

    // Distancia entre centros
    double distancia = desplazamiento.norma();

    // Suma de radios
    double distanciaContacto = radioA + radioB;

    // Si no existe contacto, terminar
    if (distancia >= distanciaContacto) {
        return;
    }

    // ======================================
    // NORMAL DE CONTACTO
    // ======================================

    Vector3D normal;

    if (distancia > 1e-12) {

        normal = desplazamiento / distancia;

    } else {

        // Direccion arbitraria si coinciden
        normal = Vector3D(1, 0, 0);

    }

    // ======================================
    // VELOCIDADES
    // ======================================

    Vector3D velocidadA(
        Y[6*indiceA + 3],
        Y[6*indiceA + 4],
        Y[6*indiceA + 5]
    );

    Vector3D velocidadB(
        Y[6*indiceB + 3],
        Y[6*indiceB + 4],
        Y[6*indiceB + 5]
    );

    // Velocidad relativa
    Vector3D velocidadRelativa = velocidadB - velocidadA;

    // Producto punto con la normal
    double velocidadNormal =
        velocidadRelativa.getX() * normal.getX() +
        velocidadRelativa.getY() * normal.getY() +
        velocidadRelativa.getZ() * normal.getZ();

    // Inversas de las masas
    double invA = 1.0 / masaA;
    double invB = 1.0 / masaB;

    // ======================================
    // CALCULAR IMPULSO
    // ======================================

    if (velocidadNormal < 0.0) {

        double impulso =
            -(1.0 + restitucion) * velocidadNormal /
            (invA + invB);

        Vector3D J = normal * impulso;

        // Actualizar velocidades
        velocidadA -= J * invA;
        velocidadB += J * invB;

    }

    // ======================================
    // CORRECCION DE PENETRACION
    // ======================================

    double penetracion = distanciaContacto - distancia;

    // Pequeña tolerancia para evitar oscilaciones
    double tolerancia = 1e-6;

    // Porcentaje de correccion
    double porcentaje = 0.8;

    double correccionMagnitud =
        std::max(penetracion - tolerancia, 0.0) *
        porcentaje / (invA + invB);

    Vector3D correccion = normal * correccionMagnitud;

    posicionA -= correccion * invA;
    posicionB += correccion * invB;

    // ======================================
    // GUARDAR ESTADO ACTUALIZADO
    // ======================================

    // Posicion A
    Y[6*indiceA]     = posicionA.getX();
    Y[6*indiceA + 1] = posicionA.getY();
    Y[6*indiceA + 2] = posicionA.getZ();

    // Posicion B
    Y[6*indiceB]     = posicionB.getX();
    Y[6*indiceB + 1] = posicionB.getY();
    Y[6*indiceB + 2] = posicionB.getZ();

    // Velocidad A
    Y[6*indiceA + 3] = velocidadA.getX();
    Y[6*indiceA + 4] = velocidadA.getY();
    Y[6*indiceA + 5] = velocidadA.getZ();

    // Velocidad B
    Y[6*indiceB + 3] = velocidadB.getX();
    Y[6*indiceB + 4] = velocidadB.getY();
    Y[6*indiceB + 5] = velocidadB.getZ();

}

// ==========================================
// RESOLVER CONTACTO CON EL PISO
// ==========================================

void Colision::resolverPiso(
    const std::vector<Particula>& particulas,
    std::vector<double>& Y,
    double zPiso,
    double restitucion
) {

    std::size_t N = particulas.size();

    if (Y.size() != 6 * N) {
        throw std::invalid_argument(
            "El vector de estado no tiene tamano 6N."
        );
    }

    for (std::size_t i = 0; i < N; i++) {

        // El centro de la particula no puede bajar de zPiso + radio
        double limiteInferior = zPiso + particulas[i].getRadio();

        if (Y[6*i + 2] < limiteInferior) {

            Y[6*i + 2] = limiteInferior;

            // Si iba hacia abajo, rebota con la restitucion
            if (Y[6*i + 5] < 0.0) {
                Y[6*i + 5] = -restitucion * Y[6*i + 5];
            }
        }
    }
}

// ==========================================
// RESOLVER CONTACTO CON UN PLANO (PARED)
// ==========================================

void Colision::resolverPlano(
    const std::vector<Particula>& particulas,
    std::vector<double>& Y,
    double nx, double ny, double nz, double d,
    double restitucion
) {

    std::size_t N = particulas.size();

    if (Y.size() != 6 * N) {
        throw std::invalid_argument(
            "El vector de estado no tiene tamano 6N."
        );
    }

    for (std::size_t i = 0; i < N; i++) {

        double radio = particulas[i].getRadio();

        double distancia =
            nx * Y[6*i] + ny * Y[6*i + 1] + nz * Y[6*i + 2];

        double penetracion = d + radio - distancia;

        if (penetracion > 0.0) {

            // Sacar la particula del plano
            Y[6*i]     += penetracion * nx;
            Y[6*i + 1] += penetracion * ny;
            Y[6*i + 2] += penetracion * nz;

            // Rebotar la componente de velocidad contra la pared
            double vn =
                nx * Y[6*i + 3] + ny * Y[6*i + 4] + nz * Y[6*i + 5];

            if (vn < 0.0) {

                double j = (1.0 + restitucion) * vn;

                Y[6*i + 3] -= j * nx;
                Y[6*i + 4] -= j * ny;
                Y[6*i + 5] -= j * nz;
            }
        }
    }
}
