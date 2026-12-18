#ifndef DERIVACION_H
#define DERIVACION_H

#include <vector>
#include <string>
#include "graficadora.h"

class Derivacion {
public:
    enum Modo { DERECHA, IZQUIERDA, CENTRAL };

    struct Resultado {
        std::vector<double> x;   // puntos donde se evaluó la derivada
        std::vector<double> d;   // valor de la derivada en cada x
    };

    Derivacion();
    Derivacion(const std::vector<double>& x, const std::vector<double>& fx);
    Derivacion(const std::vector<Graficadora::Punto2D>& pts);

    // Datos
    void setDatos(const std::vector<double>& x, const std::vector<double>& fx);
    void agregarPunto(double x, double y);
    void pedirPuntos();
    const std::vector<double>& getX() const;
    const std::vector<double>& getFx() const;

    // Polinomio de Lagrange
    std::string polinomio() const;
    double evaluar(double x) const;

    // Derivadas sobre datos tabulados
    Resultado derecha() const;
    Resultado izquierda() const;
    Resultado central() const;
    Resultado derivar(Modo m) const;

    // Derivadas del polinomio interpolante
    double derivadaDerecha(double x0, double h) const;
    double derivadaIzquierda(double x0, double h) const;
    double derivadaCentral(double x0, double h) const;
    Resultado derivarPolinomio(Modo m, double a, double b, int n, double h) const;

private:
    std::vector<double> x_, fx_;
    static std::string fmt(double v);
};

#endif