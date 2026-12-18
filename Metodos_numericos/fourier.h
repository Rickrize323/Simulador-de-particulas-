
#pragma once
#include <vector>
#include <complex>
#include <cmath>
#include <chrono>
#include "graficadora.h"

void dft(const std::vector<double>& x, std::vector<std::complex<double>>& F);
void dft(const std::vector<Graficadora::Punto2D>& pts, std::vector<std::complex<double>>& F);
void fft(std::vector<std::complex<double>>& a);
void ifft(std::vector<std::complex<double>>& a);
std::vector<double> filtrarFrecuenciasFFT(const std::vector<double>& x, int kmin, int kmax);
double estimarTiempoFFT(const std::vector<double>& x);

void idft(const std::vector<std::complex<double>>& F, std::vector<double>& x);

std::vector<double> dftAmplitud(const std::vector<double>& x, int K);
std::vector<double> dftAmplitud(const std::vector<Graficadora::Punto2D>& pts, int K);

double estimarTiempoDFT(const std::vector<double>& x, int K);

std::vector<double> filtrarFrecuencias(const std::vector<double>& x, int kmin, int kmax);

std::vector<Graficadora::Punto2D> filtrarFrecuencias(
    const std::vector<Graficadora::Punto2D>& pts,
    int kmin,
    int kmax
);
