#include "integracion.h"
#include <algorithm>
#include <cmath>
using namespace std;

// Recibe: función f, límites [a,b], N subintervalos
// Devuelve: aproximación de ∫f(x)dx por regla del trapecio
// Uso: integrar función continua con lambda
// Sintaxis: integrarTrapecios([](double x){ return f(x); }, a, b, N)
double integrarTrapecios(function<double(double)> f, double a, double b, int N) {
    double h = (b - a) / N, s = f(a) + f(b);
    for (int i = 1; i < N; i++) s += 2.0 * f(a + i * h);
    return s * h / 2.0;
}

// Recibe: función f, límites [a,b], N subintervalos (se fuerza par internamente)
// Devuelve: aproximación de ∫f(x)dx por regla de Simpson 1/3
// Uso: más preciso que trapecios para funciones suaves
// Sintaxis: integrarSimpson([](double x){ return f(x); }, a, b, N)
double integrarSimpson(function<double(double)> f, double a, double b, int N) {
    if (N % 2 != 0) N++;
    double h = (b - a) / N, s = f(a) + f(b);
    for (int i = 1; i < N; i++)
        s += (i % 2 == 0 ? 2.0 : 4.0) * f(a + i * h);
    return s * h / 3.0;
}

// Recibe: vectores x[] y y[] de datos tabulados (mismo tamaño)
// Devuelve: aproximación de ∫y dx por trapecios
// Uso: integrar datos numéricos sin función explícita
// Sintaxis: integrarTrapeciosDatos(x, y)
double integrarTrapeciosDatos(const vector<double>& x, const vector<double>& y) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < x.size(); i++)
        s += (x[i+1] - x[i]) * (y[i] + y[i+1]) / 2.0;
    return s;
}

// Recibe: vectores x[] y y[] de datos tabulados
// Devuelve: suma superior (rectángulos con el máximo de cada par)
// Uso: cota superior del área real
// Sintaxis: integrarMaximos(x, y)
double integrarMaximos(const vector<double>& x, const vector<double>& y) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < x.size(); i++)
        s += (x[i+1] - x[i]) * max(y[i], y[i+1]);
    return s;
}

// Recibe: vectores x[] y y[] de datos tabulados
// Devuelve: suma inferior (rectángulos con el mínimo de cada par)
// Uso: cota inferior del área real
// Sintaxis: integrarMinimos(x, y)
double integrarMinimos(const vector<double>& x, const vector<double>& y) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < x.size(); i++)
        s += (x[i+1] - x[i]) * min(y[i], y[i+1]);
    return s;
}

// Recibe: vector de Punto2D
// Devuelve: aproximación de ∫y dx por trapecios
// Uso: integrar directamente desde muestreo graficable
// Sintaxis: integrarTrapeciosDatos(muestreo)
double integrarTrapeciosDatos(const vector<Graficadora::Punto2D>& pts) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < pts.size(); i++)
        s += (pts[i+1].x - pts[i].x) * (pts[i].y + pts[i+1].y) / 2.0;
    return s;
}

// Recibe: vector de Punto2D
// Devuelve: suma superior
// Uso: cota superior desde muestreo graficable
// Sintaxis: integrarMaximos(muestreo)
double integrarMaximos(const vector<Graficadora::Punto2D>& pts) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < pts.size(); i++)
        s += (pts[i+1].x - pts[i].x) * max(pts[i].y, pts[i+1].y);
    return s;
}

// Recibe: vector de Punto2D
// Devuelve: suma inferior
// Uso: cota inferior desde muestreo graficable
// Sintaxis: integrarMinimos(muestreo)
double integrarMinimos(const vector<Graficadora::Punto2D>& pts) {
    double s = 0.0;
    for (size_t i = 0; i + 1 < pts.size(); i++)
        s += (pts[i+1].x - pts[i].x) * min(pts[i].y, pts[i+1].y);
    return s;
}