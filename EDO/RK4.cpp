// ===== RK4.cpp =====
#include "RK4.h"
#include <stdexcept>

vector<double> RK4::paso(double t, const vector<double>& y, double h, const Funcion& f) const {

    size_t n = y.size();

    vector<double> k1 = f(t, y);

    vector<double> aux(n);
    for(size_t i = 0; i < n; i++)
        aux[i] = y[i] + (h/2.0) * k1[i];

    vector<double> k2 = f(t + h/2.0, aux);

    for(size_t i = 0; i < n; i++)
        aux[i] = y[i] + (h/2.0) * k2[i];

    vector<double> k3 = f(t + h/2.0, aux);

    for(size_t i = 0; i < n; i++)
        aux[i] = y[i] + h * k3[i];

    vector<double> k4 = f(t + h, aux);

    if(k1.size() != n || k2.size() != n || k3.size() != n || k4.size() != n)
        throw invalid_argument("La funcion devolvio dimensiones incorrectas");

    vector<double> resultado(n);

    for(size_t i = 0; i < n; i++)
        resultado[i] = y[i] + (h/6.0) * (k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);

    return resultado;
}