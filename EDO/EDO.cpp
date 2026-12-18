#include "EDO.h"

#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <iomanip>

using namespace std;

EDO::EDO(Funcion f) : funcion(std::move(f)) {}

vector<PuntoEDO> EDO::resolver(
    const Integrador& metodo,
    double t0,
    double tf,
    double h,
    const vector<double>& y0
) const {

    if(h <= 0)
        throw invalid_argument("El paso h debe ser positivo");

    if(tf < t0)
        throw invalid_argument("El tiempo final debe ser mayor o igual al inicial");

    vector<PuntoEDO> solucion;

    double t = t0;
    vector<double> y = y0;

    solucion.push_back({t, y});

    while(t < tf) {

        double paso = min(h, tf - t);

        y = metodo.paso(t, y, paso, funcion);

        t += paso;

        solucion.push_back({t, y});
    }

    return solucion;
}


void EDO::ps(
    const Integrador& metodo,
    double t0,
    double tf,
    double h,
    const vector<double>& y0
) const {

    if(h <= 0)
        throw invalid_argument("El paso h debe ser positivo");

    if(tf < t0)
        throw invalid_argument("El tiempo final debe ser mayor o igual al inicial");

    vector<Graficadora::Punto2D> solucion1;

    double t = t0;
    vector<double> y = y0;

    solucion1.push_back({t, (double)y[0]});

    while(t < tf) {

        double paso = min(h, tf - t);

        y = metodo.paso(t, y, paso, funcion);

        t += paso;

        solucion1.push_back({t, y[t]});
    }

    Graficadora g;
    g.agregarCurva2D("p1", solucion1, "blue");
}

void exportarCSV(const vector<PuntoEDO>& trayectoria, const string& archivo) {

    ofstream out(archivo);
    out << setprecision(10);

    out << "t";
    for (size_t i = 0; i < trayectoria[0].y.size(); ++i)
        out << ",y" << i;
    out << "\n";

    for (const auto& n : trayectoria) {
        out << n.t;
        for (double val : n.y)
            out << "," << val;
        out << "\n";
    }
}