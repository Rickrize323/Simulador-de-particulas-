#pragma once
#include <vector>
#include <functional>

// Paso de muestreo h. Con incluirExtremo=false el periodo es [x0, xN) (lo que necesita la DFT).
double pasoMuestreo(double x0, double x1, int N, bool incluirExtremo = false);

// Muestrea una funcion en N puntos equiespaciados.
std::vector<double> muestrearFuncion(std::function<double(double)> f,
                                     double x0, double x1, int N,
                                     bool incluirExtremo = false);

// Muestrea el spline cubico natural en N puntos equiespaciados.
std::vector<double> muestrearSpline(const std::vector<double>& x,
                                    const std::vector<double>& y,
                                    int N, bool incluirExtremo = false);

// Igual, pero devuelve tambien las abscisas xs.
void muestrearSplineXY(const std::vector<double>& x, const std::vector<double>& y,
                       int N, std::vector<double>& xs, std::vector<double>& ys,
                       bool incluirExtremo = false);

// Repite la senal P veces (periodicidad artificial para alimentar a Fourier).
std::vector<double> repetirPeriodos(const std::vector<double>& s, int P);

// Guarda/lee senal como "x y" por linea.
bool guardarSenal(const char* archivo, const std::vector<double>& xs, const std::vector<double>& ys);
bool leerSenal(const char* archivo, std::vector<double>& xs, std::vector<double>& ys);