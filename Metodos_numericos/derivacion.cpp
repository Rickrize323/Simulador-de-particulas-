#include "derivacion.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "graficadora.h"
using namespace std;

// Recibe: nada
// Devuelve: objeto Derivacion vacío
// Uso: crear objeto y luego cargar datos con setDatos() o agregarPunto()
// Sintaxis: Derivacion d
Derivacion::Derivacion() {}

// Recibe: vector x[] de abscisas, vector fx[] de valores f(x)
// Devuelve: objeto Derivacion listo para derivar
// Uso: cuando ya tienes los datos en vectores separados
// Sintaxis: Derivacion d(x, fx)
Derivacion::Derivacion(const vector<double>& x, const vector<double>& fx) : x_(x), fx_(fx) {}

// Recibe: vector de Punto2D
// Devuelve: objeto Derivacion listo para derivar
// Uso: cuando ya tienes el muestreo como vector de puntos graficables
// Sintaxis: Derivacion d(muestreo)
Derivacion::Derivacion(const vector<Graficadora::Punto2D>& pts) {
    for (const auto& p : pts) {
        x_.push_back(p.x);
        fx_.push_back(p.y);
    }
}

// Recibe: vector x[] y vector fx[]
// Devuelve: nada (reemplaza los datos internos)
// Uso: reusar el objeto con nuevos datos
// Sintaxis: d.setDatos(x, fx)
void Derivacion::setDatos(const vector<double>& x, const vector<double>& fx) { x_ = x; fx_ = fx; }

// Recibe: valor x, valor y = f(x)
// Devuelve: nada (agrega un punto al final)
// Uso: construir datos punto a punto
// Sintaxis: d.agregarPunto(x, y)
void Derivacion::agregarPunto(double x, double y) { x_.push_back(x); fx_.push_back(y); }

// Recibe: nada (lee de consola)
// Devuelve: nada (llena x_ y fx_ internamente)
// Uso: captura interactiva de datos
// Sintaxis: d.pedirPuntos()
void Derivacion::pedirPuntos() {
    int n;
    cout << "Numero de puntos: ";
    cin >> n;
    x_.clear(); fx_.clear();
    for (int i = 0; i < n; i++) {
        double x, y;
        cout << "X = ";    cin >> x;
        cout << "f(X) = "; cin >> y;
        agregarPunto(x, y);
    }
}

// Recibe: nada
// Devuelve: referencia constante al vector x_
// Sintaxis: d.getX()
const vector<double>& Derivacion::getX()  const { return x_; }

// Recibe: nada
// Devuelve: referencia constante al vector fx_
// Sintaxis: d.getFx()
const vector<double>& Derivacion::getFx() const { return fx_; }

// Recibe: valor double v
// Devuelve: string con el número, entre paréntesis si es negativo
// Uso: interno para construir la cadena del polinomio
// Sintaxis: fmt(v)
string Derivacion::fmt(double v) {
    ostringstream os;
    os << setprecision(10) << v;
    return v < 0 ? "(" + os.str() + ")" : os.str();
}

// Recibe: nada (usa x_ y fx_ internos)
// Devuelve: string con el polinomio de Lagrange en formato gnuplot
// Uso: pegar expresión directamente en agregarFuncionTexto2D()
// Sintaxis: d.polinomio()
string Derivacion::polinomio() const {
    string total;
    int n = (int)x_.size();
    for (int k = 0; k < n; k++) {
        double den = 1;
        string num;
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            den *= x_[k] - x_[i];
            if (!num.empty()) num += "*";
            num += "(x-" + fmt(x_[i]) + ")";
        }
        if (den == 0.0) continue;
        if (num.empty()) num = "1";
        if (!total.empty()) total += " + ";
        total += fmt(fx_[k]) + " * " + num + "/" + fmt(den);
    }
    return total;
}

// Recibe: valor x donde evaluar
// Devuelve: f(x) según el polinomio de Lagrange
// Uso: evaluar el polinomio interpolante en un punto
// Sintaxis: d.evaluar(x)
double Derivacion::evaluar(double x) const {
    double suma = 0;
    int n = (int)x_.size();
    for (int k = 0; k < n; k++) {
        double t = 1;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            double den = x_[k] - x_[i];
            if (den == 0.0) { ok = false; break; }
            t *= (x - x_[i]) / den;
        }
        if (ok) suma += fx_[k] * t;
    }
    return suma;
}

// Recibe: nada (usa x_ y fx_ internos)
// Devuelve: Resultado con pares (x[i], f'(x[i])) — pierde el último punto
// Uso: derivada hacia adelante sobre datos tabulados
// Sintaxis: d.derecha()
Derivacion::Resultado Derivacion::derecha() const {
    Resultado r;
    for (size_t i = 0; i + 1 < x_.size(); i++) {
        r.x.push_back(x_[i]);
        r.d.push_back((fx_[i + 1] - fx_[i]) / (x_[i + 1] - x_[i]));
    }
    return r;
}

// Recibe: nada (usa x_ y fx_ internos)
// Devuelve: Resultado con pares (x[i], f'(x[i])) — pierde el primer punto
// Uso: derivada hacia atrás sobre datos tabulados
// Sintaxis: d.izquierda()
Derivacion::Resultado Derivacion::izquierda() const {
    Resultado r;
    for (size_t i = 1; i < x_.size(); i++) {
        r.x.push_back(x_[i]);
        r.d.push_back((fx_[i] - fx_[i - 1]) / (x_[i] - x_[i - 1]));
    }
    return r;
}

// Recibe: nada (usa x_ y fx_ internos)
// Devuelve: Resultado con pares (x[i], f'(x[i])) — pierde primer y último punto
// Uso: derivada centrada sobre datos tabulados, más precisa que derecha/izquierda
// Sintaxis: d.central()
Derivacion::Resultado Derivacion::central() const {
    Resultado r;
    for (size_t i = 1; i + 1 < x_.size(); i++) {
        r.x.push_back(x_[i]);
        r.d.push_back((fx_[i + 1] - fx_[i - 1]) / (x_[i + 1] - x_[i - 1]));
    }
    return r;
}

// Recibe: Modo m = DERECHA | IZQUIERDA | CENTRAL
// Devuelve: Resultado según el modo elegido
// Uso: elegir método con una variable en lugar de llamar la función directamente
// Sintaxis: d.derivar(Derivacion::CENTRAL)
Derivacion::Resultado Derivacion::derivar(Modo m) const {
    if (m == DERECHA)   return derecha();
    if (m == IZQUIERDA) return izquierda();
    return central();
}

// Recibe: punto x0, paso h
// Devuelve: f'(x0) por diferencia hacia adelante sobre el polinomio de Lagrange
// Uso: derivada en un punto específico via Lagrange
// Sintaxis: d.derivadaDerecha(x0, h)
double Derivacion::derivadaDerecha(double x0, double h) const {
    return (evaluar(x0 + h) - evaluar(x0)) / h;
}

// Recibe: punto x0, paso h
// Devuelve: f'(x0) por diferencia hacia atrás sobre el polinomio de Lagrange
// Uso: derivada en un punto específico via Lagrange
// Sintaxis: d.derivadaIzquierda(x0, h)
double Derivacion::derivadaIzquierda(double x0, double h) const {
    return (evaluar(x0) - evaluar(x0 - h)) / h;
}

// Recibe: punto x0, paso h
// Devuelve: f'(x0) por diferencia centrada sobre el polinomio de Lagrange
// Uso: derivada en un punto específico via Lagrange, más precisa
// Sintaxis: d.derivadaCentral(x0, h)
double Derivacion::derivadaCentral(double x0, double h) const {
    return (evaluar(x0 + h) - evaluar(x0 - h)) / (2 * h);
}

// Recibe: Modo m, extremos [a,b], n puntos, paso h
// Devuelve: Resultado con n pares (x, f'(x)) evaluados sobre el polinomio
// Uso: derivar el polinomio de Lagrange en un rango completo
// Sintaxis: d.derivarPolinomio(Derivacion::CENTRAL, a, b, n, h)
Derivacion::Resultado Derivacion::derivarPolinomio(Modo m, double a, double b, int n, double h) const {
    Resultado r;
    for (int i = 0; i < n; i++) {
        double x0 = (n > 1) ? a + (b - a) * i / (n - 1) : a;
        double d;
        if (m == DERECHA)        d = derivadaDerecha(x0, h);
        else if (m == IZQUIERDA) d = derivadaIzquierda(x0, h);
        else                     d = derivadaCentral(x0, h);
        r.x.push_back(x0);
        r.d.push_back(d);
    }
    return r;
}