#pragma once
#include <vector>
#include <functional>
using namespace std;

using Funcion = function<vector<double>(double, const vector<double>&)>;

class Integrador {
public:
    virtual ~Integrador() = default;

    virtual vector<double> paso(
        double t,
        const vector<double>& y,
        double h,
        const Funcion& f
    ) const = 0;
};