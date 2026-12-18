#include <iostream>
#include "Metodos_numericos\graficadora.h"
#include <cmath>
#include <vector>
#include <iomanip>

using namespace std;

double funcion(double x, double y){
    return y - pow(x,2) + 1;
}

double solucion(double x){
    return pow(x+1,2) - 0.5 * exp(x);
}

int main(){

    vector<Graficadora::Punto2D> w;
    vector<Graficadora::Punto2D> errorRK4;

    double inicio = 0;
    double lim = 2;
    double paso = 0.5;
    double valor_inicial = 0.5;
    double wi = valor_inicial;

    // =========================
    // METODO RK4
    // =========================

    w.push_back({inicio, wi});

    cout << fixed << setprecision(8);

    cout << "\n";
    cout << "================================================================================================\n";
    cout << setw(6) << "i"
         << setw(10) << "x_i"
         << setw(16) << "w_i"
         << setw(16) << "k1"
         << setw(16) << "k2"
         << setw(16) << "k3"
         << setw(16) << "k4" << endl;
    cout << "================================================================================================\n";

    int paso_num = 0;

    for(double i = inicio; i < lim; i = i + paso){

        double k1 = paso * funcion(i, wi);
        double k2 = paso * funcion(i + paso / 2, wi + 1.0/2 * k1);
        double k3 = paso * funcion(i + paso / 2, wi + 1.0/2 * k2);
        double k4 = paso * funcion(i + paso, wi + k3);

        cout << setw(6) << paso_num
             << setw(10) << i
             << setw(16) << wi
             << setw(16) << k1
             << setw(16) << k2
             << setw(16) << k3
             << setw(16) << k4 << endl;

        wi = wi + 1.0/6 * (k1 + 2*k2 + 2*k3 + k4);

        w.push_back({i + paso, wi});
        paso_num++;
    }

    cout << "================================================================================================\n";

    // =========================
    // CALCULO DE ERRORES
    // =========================

    cout << "\n";
    cout << "==========================================================\n";
    cout << setw(8) << "X"
         << setw(16) << "Analitica"
         << setw(16) << "RK4"
         << setw(16) << "Error RK4" << endl;

    cout << "==========================================================\n";

    for(int i = 0; i < w.size(); i++){

        double x = w[i].x;

        double analitica = solucion(x);

        double errRK4 = abs(analitica - w[i].y);

        errorRK4.push_back({x, errRK4});

        cout << setw(8) << x
             << setw(16) << analitica
             << setw(16) << w[i].y
             << setw(16) << errRK4 << endl;
    }

    cout << "==========================================================\n";

    // =========================
    // GRAFICAS
    // =========================

    Graficadora g;

    g.agregarPuntos2D("", w, "blue");
    g.agregarCurva2D("RK4", w, "blue");

    g.agregarCurva2D("Error RK4", errorRK4, "red");

    g.agregarFuncionTexto2D(
        "Solucion analitica",
        "(x+1)**2 - 0.5 * exp(x)",
        "green"
    );

    g.setAutoRango(true);
    g.setInteractivo(true);
    g.graficar("RK4.plt", "si");

}