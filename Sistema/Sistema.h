#pragma once

#include "../Particulas/Particula.h"
#include "../Vector/Vector.h"
#include "../EDO/EDO.h"
#include "../EDO/Integrador.h"
#include "../Interaccion/Interaccion.h"

#include <array>
#include <string>
#include <vector>
#include <memory>
#include <cstddef>

class Sistema {

private:

    // ==========================================
    // ATRIBUTOS
    // ==========================================

    std::vector<Particula> particulas;

    std::vector<std::unique_ptr<Interaccion>> interacciones;

    // Piso horizontal opcional
    bool hayPiso = false;
    double zPiso = 0.0;

    // Paredes: {nx, ny, nz, d}
    std::vector<std::array<double, 4>> paredes;


    // ==========================================
    // CALCULOS INTERNOS
    // ==========================================

    std::vector<Vector3D> calcularFuerzas(
        double t,
        const std::vector<double>& Y
    ) const;

    // Funde dentro de un agujero negro cualquier particula que
    // cruce su radio de horizonte de eventos (conserva masa y
    // momento lineal, crece el radio conservando "volumen")
    void resolverAcrecion(
        std::vector<double>& Y,
        const std::vector<std::size_t>& indicesAgujerosNegros,
        std::vector<bool>& absorbida
    );


public:

    // ==========================================
    // CONSTRUCTOR
    // ==========================================

    Sistema();


    // ==========================================
    // ADMINISTRACION DE PARTICULAS
    // ==========================================

    void agregarParticula(const Particula& particula);

    void eliminarParticula(std::size_t indice);


    // ==========================================
    // ADMINISTRACION DE INTERACCIONES
    // ==========================================

    void agregarInteraccion(
        std::unique_ptr<Interaccion> interaccion
    );

    void eliminarInteraccion(std::size_t indice);

    std::size_t getCantidadInteracciones() const;


    // ==========================================
    // PISO Y PAREDES
    // ==========================================

    void activarPiso(double z);

    void agregarPared(double nx, double ny, double nz, double d);

    const std::vector<std::array<double, 4>>& getParedes() const;


    // ==========================================
    // GETTERS
    // ==========================================

    std::size_t getCantidad() const;

    const Particula& getParticula(std::size_t indice) const;

    const std::vector<std::unique_ptr<Interaccion>>& getInteracciones() const;


    // ==========================================
    // ECUACIONES DIFERENCIALES
    // ==========================================

    std::vector<double> EC_DIF(
        double t,
        const std::vector<double>& Y
    ) const;


    // ==========================================
    // SIMULACION
    // ==========================================

    std::vector<PuntoEDO> simular(
        double t0,
        double tf,
        double h,
        const Integrador& metodo,
        double restitucion = 1.0,
        const std::vector<std::size_t>& indicesAgujerosNegros = {}
    );


    // ==========================================
    // ENERGIA
    // ==========================================

    double calcularEnergiaTotal(const std::vector<double>& Y) const;

    void exportarEnergiaCSV(
        const std::vector<PuntoEDO>& trayectoria,
        const std::string& archivo
    ) const;

};