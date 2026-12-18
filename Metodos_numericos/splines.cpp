#include "splines.h"
#include <cmath>
#include <algorithm>
using namespace std;

// Recibe: puntos de control x[] y y[] (n >= 3, x estrictamente creciente)
// Devuelve: vector M[] de n segundas derivadas (condición natural: M[0]=M[n-1]=0)
// Uso: llamar una vez antes de evaluar el spline en múltiples puntos
// Sintaxis: segundasDerivadas(x, y)
vector<double> segundasDerivadas(const vector<double>& x, const vector<double>& y) {
    int n = (int)x.size();
    vector<double> M(n, 0.0);
    if (n < 3) return M;

    int m = n - 2;
    vector<double> a(m), b(m), c(m), d(m);

    for (int i = 0; i < m; i++) {
        int k = i + 1;
        double h0 = x[k] - x[k-1];
        double h1 = x[k+1] - x[k];
        a[i] = h0;
        b[i] = 2.0 * (h0 + h1);
        c[i] = h1;
        d[i] = 6.0 * ((y[k+1] - y[k]) / h1 - (y[k] - y[k-1]) / h0);
    }

    vector<double> cp(m), dp(m);
    cp[0] = c[0] / b[0];
    dp[0] = d[0] / b[0];
    for (int i = 1; i < m; i++) {
        double den = b[i] - a[i] * cp[i-1];
        cp[i] = c[i] / den;
        dp[i] = (d[i] - a[i] * dp[i-1]) / den;
    }

    M[n-2] = dp[m-1];
    for (int i = m - 2; i >= 0; i--)
        M[i+1] = dp[i] - cp[i] * M[i+2];

    return M;
}

// Recibe: puntos de control x[], y[], segundas derivadas M[], valor xv a evaluar
// Devuelve: y(xv) interpolado — NAN si xv está fuera de [x[0], x[n-1]]
// Uso: evaluar el spline en un punto después de calcular M con segundasDerivadas
// Sintaxis: evaluarSpline(x, y, M, xv)
double evaluarSpline(const vector<double>& x, const vector<double>& y,
                     const vector<double>& M, double xv) {
    int n = (int)x.size();
    if (n < 2 || xv < x.front() || xv > x.back()) return NAN;

    int i = (int)(upper_bound(x.begin(), x.end(), xv) - x.begin()) - 1;
    if (i < 0) i = 0;
    if (i > n - 2) i = n - 2;

    double h  = x[i+1] - x[i];
    double dx = xv - x[i];
    double b  = (y[i+1] - y[i]) / h - h * (2.0 * M[i] + M[i+1]) / 6.0;

    return y[i] + b * dx + (M[i] / 2.0) * dx * dx
         + ((M[i+1] - M[i]) / (6.0 * h)) * dx * dx * dx;
}