#include "Verlet.h"
#include <stdexcept>

vector<double> Verlet::paso(double t, const vector<double>& y, double h, const Funcion& f) const {

    size_t n = y.size();

    if(n % 6 != 0)
        throw invalid_argument("Verlet espera bloques de 6 (posicion+velocidad) por particula");

    size_t N = n / 6;

    // dY1 = f(t,y) -> [v, a] 
    vector<double> dY1 = f(t, y);

    if(dY1.size() != n)
        throw invalid_argument("La funcion devolvio dimensiones incorrectas");

    // x_n+1 = x_n + v_n*h + 0.5*a_n*h^2
    vector<double> yMedio = y;

    for(size_t i = 0; i < N; i++) {
        for(size_t k = 0; k < 3; k++) {
            size_t pos = 6*i + k;
            size_t vel = 6*i + 3 + k;

            yMedio[pos] = y[pos] + y[vel]*h + 0.5*dY1[vel]*h*h;
        }
    }

    // a_n+1 evaluada en la nueva posicion
    vector<double> dY2 = f(t + h, yMedio);

    if(dY2.size() != n)
        throw invalid_argument("La funcion devolvio dimensiones incorrectas");

    // v_{n+1} = v_n + 0.5*(a_n + a_{n+1})*h
    vector<double> resultado = yMedio;

    for(size_t i = 0; i < N; i++) {
        for(size_t k = 0; k < 3; k++) {
            size_t vel = 6*i + 3 + k;

            resultado[vel] = y[vel] + 0.5*(dY1[vel] + dY2[vel])*h;
        }
    }

    return resultado;
}