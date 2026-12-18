#include "muestreo.h"
#include "splines.h"
#include <fstream>
#include <iomanip>
using namespace std;

// Recibe: extremos [x0,x1], N puntos, incluirExtremo=true incluye x1
// Devuelve: tamaño del paso h entre muestras
// Uso: calcular h antes de muestrear manualmente
// Sintaxis: pasoMuestreo(x0, x1, N, incluirExtremo)
double pasoMuestreo(double x0, double x1, int N, bool incluirExtremo) {
    int d = incluirExtremo ? N - 1 : N;
    if (d < 1) d = 1;
    return (x1 - x0) / d;
}

// Recibe: función f, extremos [x0,x1], N muestras, incluirExtremo
// Devuelve: vector de N valores f(x_i) uniformemente espaciados
// Uso: discretizar función continua para DFT o graficación
// Sintaxis: muestrearFuncion([](double x){ return f(x); }, x0, x1, N, incluirExtremo)
vector<double> muestrearFuncion(function<double(double)> f, double x0, double x1,
                                int N, bool incluirExtremo) {
    double h = pasoMuestreo(x0, x1, N, incluirExtremo);
    vector<double> s(N);
    for (int i = 0; i < N; i++) s[i] = f(x0 + i * h);
    return s;
}

// Recibe: puntos de control x[], y[], N muestras, xs[] y ys[] por referencia, incluirExtremo
// Devuelve: nada (llena xs y ys con N puntos uniformes sobre el spline)
// Uso: obtener par (x,y) del spline listo para graficar o para DFT
// Sintaxis: muestrearSplineXY(x, y, N, xs, ys, incluirExtremo)
void muestrearSplineXY(const vector<double>& x, const vector<double>& y, int N,
                       vector<double>& xs, vector<double>& ys, bool incluirExtremo) {
    vector<double> M = segundasDerivadas(x, y);
    double x0 = x.front(), x1 = x.back();
    double h = pasoMuestreo(x0, x1, N, incluirExtremo);
    xs.assign(N, 0.0);
    ys.assign(N, 0.0);
    for (int i = 0; i < N; i++) {
        double xv = x0 + i * h;
        if (xv > x1) xv = x1;
        xs[i] = xv;
        ys[i] = evaluarSpline(x, y, M, xv);
    }
}

// Recibe: puntos de control x[], y[], N muestras, incluirExtremo
// Devuelve: solo los valores y[] del spline evaluado
// Uso: cuando solo necesitas las amplitudes para DFT
// Sintaxis: muestrearSpline(x, y, N, incluirExtremo)
vector<double> muestrearSpline(const vector<double>& x, const vector<double>& y,
                               int N, bool incluirExtremo) {
    vector<double> xs, ys;
    muestrearSplineXY(x, y, N, xs, ys, incluirExtremo);
    return ys;
}

// Recibe: vector s[] de una señal, entero P = número de repeticiones
// Devuelve: señal repetida P veces en un solo vector
// Uso: sintetizar señal periódica antes de transformarla
// Sintaxis: repetirPeriodos(s, P)
vector<double> repetirPeriodos(const vector<double>& s, int P) {
    vector<double> r;
    r.reserve(s.size() * (size_t)(P > 0 ? P : 0));
    for (int p = 0; p < P; p++) r.insert(r.end(), s.begin(), s.end());
    return r;
}

// Recibe: nombre de archivo, vectores xs[] y ys[]
// Devuelve: true si se guardó bien, false si falló
// Uso: persistir señal en disco para leerla después
// Sintaxis: guardarSenal("archivo.dat", xs, ys)
bool guardarSenal(const char* archivo, const vector<double>& xs, const vector<double>& ys) {
    ofstream out(archivo);
    if (!out) return false;
    out << setprecision(12);
    for (size_t i = 0; i < xs.size() && i < ys.size(); i++)
        out << xs[i] << ' ' << ys[i] << '\n';
    return true;
}

// Recibe: nombre de archivo, referencias xs[] y ys[] donde se cargan los datos
// Devuelve: true si se leyó bien, false si falló
// Uso: cargar señal guardada previamente
// Sintaxis: leerSenal("archivo.dat", xs, ys)
bool leerSenal(const char* archivo, vector<double>& xs, vector<double>& ys) {
    ifstream in(archivo);
    if (!in) return false;
    xs.clear(); ys.clear();
    double a, b;
    while (in >> a >> b) { xs.push_back(a); ys.push_back(b); }
    return true;
}