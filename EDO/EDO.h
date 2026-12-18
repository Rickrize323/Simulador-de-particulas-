#pragma once

#include "Integrador.h"
#include <vector>
#include <string>
#include "..\Metodos_numericos\graficadora.h"

struct PuntoEDO {
    double t;
    std::vector<double> y;
};

class EDO {

private:

    Funcion funcion; // dy/dt = f(t,y)

public:

    EDO(Funcion f);

    // Resuelve de t0 a tf con paso h usando el metodo recibido
    // (Euler, RK4, Verlet... cualquiera que implemente Integrador)
    std::vector<PuntoEDO> resolver(
        const Integrador& metodo,
        double t0,
        double tf,
        double h,
        const std::vector<double>& y0
    ) const;
    void ps(const Integrador& metodo, double t0, double tf, double h, const std::vector<double>& y0) const;

};

void exportarCSV(const std::vector<PuntoEDO>& trayectoria, const std::string& archivo);