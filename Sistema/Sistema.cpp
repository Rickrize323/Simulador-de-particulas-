#include "Sistema.h"
#include <cmath>
#include <stdexcept>
#include "../Colision/Colision.h"
#include <algorithm>
#include <fstream> 
#include <iomanip>

// =====================================================
// CONSTRUCTOR
// =====================================================

Sistema::Sistema() {}


// =====================================================
// ADMINISTRACION DE PARTICULAS
// =====================================================

void Sistema::agregarParticula(const Particula& particula) {

    if (particula.getMasa() <= 0.0) {
        throw std::invalid_argument(
            "La masa debe ser positiva."
        );
    }

    particulas.push_back(particula);

}


void Sistema::eliminarParticula(std::size_t indice) {

    if (indice >= particulas.size()) {
        throw std::out_of_range(
            "Indice de particula fuera de rango."
        );
    }

    particulas.erase(particulas.begin() + indice);

}


// =====================================================
// ADMINISTRACION DE INTERACCIONES
// =====================================================

void Sistema::agregarInteraccion(
    std::unique_ptr<Interaccion> interaccion
) {

    if (!interaccion) {
        throw std::invalid_argument(
            "La interaccion no puede ser nula."
        );
    }

    interacciones.push_back(std::move(interaccion));

}


void Sistema::eliminarInteraccion(std::size_t indice) {

    if (indice >= interacciones.size()) {
        throw std::out_of_range(
            "Indice de interaccion fuera de rango."
        );
    }

    interacciones.erase(interacciones.begin() + indice);

}

void Sistema::activarPiso(double z) {

    hayPiso = true;
    zPiso = z;

}

void Sistema::agregarPared(double nx, double ny, double nz, double d) {

    double norma = std::sqrt(nx*nx + ny*ny + nz*nz);

    if (norma < 1e-12) {
        throw std::invalid_argument(
            "La normal de la pared no puede ser cero."
        );
    }

    paredes.push_back({nx / norma, ny / norma, nz / norma, d / norma});

}

const std::vector<std::array<double, 4>>& Sistema::getParedes() const {

    return paredes;

}


std::size_t Sistema::getCantidadInteracciones() const {

    return interacciones.size();

}


// =====================================================
// GETTERS
// =====================================================

std::size_t Sistema::getCantidad() const {

    return particulas.size();

}


const Particula& Sistema::getParticula(std::size_t indice) const {

    return particulas.at(indice);

}

const std::vector<std::unique_ptr<Interaccion>>&
Sistema::getInteracciones() const {

    return interacciones;

}


// =====================================================
// CALCULO DE FUERZAS
// =====================================================

std::vector<Vector3D> Sistema::calcularFuerzas(
    double t,
    const std::vector<double>& Y
) const {

    std::size_t N = particulas.size();

    if (Y.size() != 6 * N) {
        throw std::invalid_argument(
            "El vector de estado no tiene tamano 6N."
        );
    }

    std::vector<Vector3D> fuerzas(
        N,
        Vector3D(0.0, 0.0, 0.0)
    );

    for (const auto& interaccion : interacciones) {

        interaccion->acumularFuerzas(
            t,
            particulas,
            Y,
            fuerzas
        );

    }

    return fuerzas;

}


// =====================================================
// ECUACIONES DIFERENCIALES
// =====================================================

std::vector<double> Sistema::EC_DIF(
    double t,
    const std::vector<double>& Y
) const {

    std::size_t N = particulas.size();

    if (Y.size() != 6 * N) {
        throw std::invalid_argument(
            "El vector de estado no tiene tamano 6N."
        );
    }

    std::vector<Vector3D> fuerzas =
        calcularFuerzas(t, Y);

    std::vector<double> dY(6 * N);

    for (std::size_t i = 0; i < N; i++) {

        double masa = particulas[i].getMasa();

        if (masa <= 0.0) {
            throw std::runtime_error(
                "La masa debe ser positiva."
            );
        }

        dY[6 * i + 0] = Y[6 * i + 3];
        dY[6 * i + 1] = Y[6 * i + 4];
        dY[6 * i + 2] = Y[6 * i + 5];

        Vector3D aceleracion = fuerzas[i] / masa;

        dY[6 * i + 3] = aceleracion.getX();
        dY[6 * i + 4] = aceleracion.getY();
        dY[6 * i + 5] = aceleracion.getZ();

    }

    return dY;

}


// =====================================================
// ACRECION EN AGUJEROS NEGROS
// =====================================================
//
// Para cada particula marcada como agujero negro, revisa si
// alguna otra particula (incluyendo otro agujero negro) cayo
// dentro de su radio de horizonte de eventos. Si es asi:
//   - fusiona las masas (se conserva la masa total)
//   - el agujero negro adopta la velocidad del centro de masa
//     (se conserva el momento lineal)
//   - el radio crece conservando "volumen": r_nuevo = cbrt(r1^3+r2^3)
//   - la particula devorada se manda muy lejos con masa residual
//     minima: deja de perturbar gravedad y deja de poder "chocar"
//     con nada, sin necesidad de reducir N (eso rompería Animacion)
// =====================================================

void Sistema::resolverAcrecion(
    std::vector<double>& Y,
    const std::vector<std::size_t>& indicesAgujerosNegros,
    std::vector<bool>& absorbida
) {

    std::size_t N = particulas.size();

    for (std::size_t bh : indicesAgujerosNegros) {

        if (bh >= N || absorbida[bh])
            continue;

        Vector3D rBH(Y[6*bh], Y[6*bh + 1], Y[6*bh + 2]);

        for (std::size_t i = 0; i < N; i++) {

            if (i == bh || absorbida[i])
                continue;

            Vector3D ri(Y[6*i], Y[6*i + 1], Y[6*i + 2]);

            double distancia = (ri - rBH).norma();

            double radioHorizonte = particulas[bh].getRadio();

            if (distancia >= radioHorizonte)
                continue;

            // ---- fusion inelastica ----

            double mBH = particulas[bh].getMasa();
            double mi  = particulas[i].getMasa();
            double mNueva = mBH + mi;

            Vector3D vBH(Y[6*bh + 3], Y[6*bh + 4], Y[6*bh + 5]);
            Vector3D vi(Y[6*i + 3], Y[6*i + 4], Y[6*i + 5]);

            Vector3D vNueva = (vBH * mBH + vi * mi) / mNueva;

            double rBHRadio = particulas[bh].getRadio();
            double riRadio  = particulas[i].getRadio();

            double rNuevo = std::cbrt(
                rBHRadio * rBHRadio * rBHRadio +
                riRadio  * riRadio  * riRadio
            );

            particulas[bh].setMasa(mNueva);
            particulas[bh].setRadio(rNuevo);

            Y[6*bh + 3] = vNueva.getX();
            Y[6*bh + 4] = vNueva.getY();
            Y[6*bh + 5] = vNueva.getZ();

            // La particula devorada: masa residual minima,
            // lejos y quieta, para que no afecte a nadie mas
            particulas[i].setMasa(1.0);
            particulas[i].setRadio(0.0);

            Y[6*i + 0] = 1.0e30;
            Y[6*i + 1] = 1.0e30;
            Y[6*i + 2] = 0.0;
            Y[6*i + 3] = 0.0;
            Y[6*i + 4] = 0.0;
            Y[6*i + 5] = 0.0;

            absorbida[i] = true;
        }
    }
}


// =====================================================
// SIMULACION GENERAL
// =====================================================


std::vector<PuntoEDO> Sistema::simular(
    double t0,
    double tf,
    double h,
    const Integrador& metodo,
    double restitucion,
    const std::vector<std::size_t>& indicesAgujerosNegros
) {

    std::size_t N = particulas.size();

    if (N == 0)
        throw std::runtime_error(
            "No hay particulas en el sistema."
        );

    if (h <= 0.0 || tf < t0)
        throw std::invalid_argument(
            "Intervalo o paso de tiempo invalido."
        );

    // ======================================
    // ESTADO INICIAL
    // ======================================

    std::vector<double> Y(6*N);

    for (std::size_t i = 0; i < N; i++) {

        Vector3D r = particulas[i].getPosicion();
        Vector3D v = particulas[i].getVelocidad();

        Y[6*i]     = r.getX();
        Y[6*i + 1] = r.getY();
        Y[6*i + 2] = r.getZ();

        Y[6*i + 3] = v.getX();
        Y[6*i + 4] = v.getY();
        Y[6*i + 5] = v.getZ();
    }

    // ======================================
    // ESTADO DE ACRECION (que particulas ya
    // fueron devoradas por un agujero negro)
    // ======================================

    std::vector<bool> absorbida(N, false);

    // ======================================
    // FUNCION DEL SISTEMA (dy/dt = f(t,y))
    // ======================================

    Funcion f = [this](double t, const std::vector<double>& estado) {
        return this->EC_DIF(t, estado);
    };

    // ======================================
    // ALMACENAR TRAYECTORIA
    // ======================================

    std::vector<PuntoEDO> trayectoria;

    trayectoria.push_back({t0, Y});

    // ======================================
    // SIMULACION PASO A PASO
    // ======================================

    double t = t0;

    while (t < tf) {

        double dt = std::min(h, tf - t);

        // ----------------------------------
        // 1. Integrar un paso con el metodo recibido
        //    (RK4, Euler, Verlet...)
        // ----------------------------------

        Y = metodo.paso(t, Y, dt, f);

        // ----------------------------------
        // 2. Resolver acrecion en agujeros negros
        //    (antes de colisiones, para que una
        //    particula devorada ya no participe
        //    en la resolucion de choques)
        // ----------------------------------

        if (!indicesAgujerosNegros.empty()) {
            resolverAcrecion(Y, indicesAgujerosNegros, absorbida);
        }

        // ----------------------------------
        // 3. Resolver colisiones
        // ----------------------------------

        Colision::resolverTodas(
            particulas,
            Y,
            restitucion
        );

        // ----------------------------------
        // 3b. Resolver contacto con el piso
        // ----------------------------------

        if (hayPiso) {
            Colision::resolverPiso(particulas, Y, zPiso, restitucion);
        }

        // ----------------------------------
        // 3c. Resolver contacto con las paredes
        // ----------------------------------

        for (const auto& p : paredes) {
            Colision::resolverPlano(
                particulas, Y,
                p[0], p[1], p[2], p[3],
                restitucion
            );
        }

        // ----------------------------------
        // 4. Actualizar tiempo
        // ----------------------------------

        t += dt;

        // ----------------------------------
        // 5. Guardar estado actualizado
        // ----------------------------------

        trayectoria.push_back({t, Y});
    }

    return trayectoria;
}

double Sistema::calcularEnergiaTotal(const std::vector<double>& Y) const {

    double energiaCinetica = 0.0;

    for (std::size_t i = 0; i < particulas.size(); i++) {

        double vx = Y[6*i + 3];
        double vy = Y[6*i + 4];
        double vz = Y[6*i + 5];

        energiaCinetica += 0.5 * particulas[i].getMasa() * (vx*vx + vy*vy + vz*vz);
    }

    double energiaPotencial = 0.0;

    for (const auto& interaccion : interacciones) {
        energiaPotencial += interaccion->energiaPotencial(particulas, Y);
    }

    return energiaCinetica + energiaPotencial;
}

void Sistema::exportarEnergiaCSV(
    const std::vector<PuntoEDO>& trayectoria,
    const std::string& archivo
) const {

    std::ofstream out(archivo);
    out << std::setprecision(10);
    out << "t,energia\n";

    for (const auto& n : trayectoria) {
        out << n.t << "," << calcularEnergiaTotal(n.y) << "\n";
    }
}