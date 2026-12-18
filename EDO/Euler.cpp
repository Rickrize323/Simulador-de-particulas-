// ===== Euler.cpp =====
#include "Euler.h"
#include <stdexcept>

vector<double> Euler::paso(double t, const vector<double>& y, double h, const Funcion& f) const {

    vector<double> k1 = f(t, y);

    if(k1.size() != y.size())
        throw invalid_argument("La funcion devolvio dimensiones incorrectas");

    vector<double> resultado(y.size());

    for(size_t i = 0; i < y.size(); i++)
        resultado[i] = y[i] + h * k1[i];

    return resultado;
}