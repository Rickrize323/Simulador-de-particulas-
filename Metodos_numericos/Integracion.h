#pragma once
#include <vector>
#include <functional>
#include "graficadora.h"

// Sobre función continua
double integrarTrapecios(std::function<double(double)> f, double a, double b, int N);
double integrarSimpson  (std::function<double(double)> f, double a, double b, int N);

// Sobre datos tabulados
double integrarTrapeciosDatos(const std::vector<double>& x, const std::vector<double>& y);
double integrarMaximos       (const std::vector<double>& x, const std::vector<double>& y);
double integrarMinimos       (const std::vector<double>& x, const std::vector<double>& y);

// Sobre Punto2D
double integrarTrapeciosDatos(const std::vector<Graficadora::Punto2D>& pts);
double integrarMaximos       (const std::vector<Graficadora::Punto2D>& pts);
double integrarMinimos       (const std::vector<Graficadora::Punto2D>& pts);