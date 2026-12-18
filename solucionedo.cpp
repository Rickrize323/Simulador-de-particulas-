
#include "Metodos_numericos\graficadora.h"
#include <vector>
#include <cmath>
#include <iostream>
#include <iomanip>
#include "EDO/EDO.h"

using namespace std;

double fun(double x){
    return -x + 2 * exp(x) - 1;
}

int main(){

    vector<Graficadora::Punto2D> puntos;
    puntos = {
        {0,1}, {0.1,1.22}, {0.2,1.362},
        {0.3,1.5282}, {0.4,1.72102},
        {0.5,1.943122}, {0.6,2.1956342},
        {0.7,2.48519762}, {0.8,2.813717382},
        {0.9,3.1850891202}, {1,3.60359803222}
    };

    vector<Graficadora::Punto2D> diferencias;

    // Tabla de resultados
    cout << fixed << setprecision(8);

    cout << "---------------------------------------------------------------\n";
    cout << setw(10) << "x"
         << setw(18) << "Euler"
         << setw(18) << "Analitica"
         << setw(18) << "Diferencia" << endl;
    cout << "---------------------------------------------------------------\n";

    for(int i = 0; i < puntos.size(); i++){

        double x = puntos[i].x;

        double analitica = fun(x);
        double euler = puntos[i].y;

        double error = abs(euler - analitica);

        diferencias.push_back({x, error});

        cout << setw(10) << x
             << setw(18) << euler
             << setw(18) << analitica
             << setw(18) << error << endl;
    }

    cout << "---------------------------------------------------------------\n";


    Graficadora g;

    g.agregarFuncionTexto2D(
        "Solucion analitica",
        "-x+2*exp(x)-1",
        "blue"
    );

    g.agregarPuntos2D("Solucion Euler", puntos, "green");
    g.agregarCurva2D("", puntos, "green");

    g.agregarPuntos2D("Error absoluto", diferencias, "red");
    g.agregarCurva2D("", diferencias, "red");

    g.setAutoRango(true);
    g.setInteractivo(true);
    g.graficar("grafiquita.plt", "si");

}
