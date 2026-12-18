#ifndef SPLINES_H
#define SPLINES_H

#include <vector>

// Segundas derivadas M[i] del spline cubico natural (M[0] = M[n-1] = 0).
std::vector<double> segundasDerivadas(const std::vector<double>& x,
                                      const std::vector<double>& y);

// Evalua S(xv). Devuelve NAN si xv esta fuera de [x.front(), x.back()].
double evaluarSpline(const std::vector<double>& x,
                     const std::vector<double>& y,
                     const std::vector<double>& M,
                     double xv);

#endif