
#include "Sistema/Sistema.h"
#include "Matriz/Matriz.h"
#include <iostream>
#include <iomanip>

using namespace std;


// =====================================================
// FUNCIÓN PARA IMPRIMIR VECTORES
// =====================================================

void imprimirVector(const Vector3D& v) {

    cout << "("
         << v.getX() << ", "
         << v.getY() << ", "
         << v.getZ() << ")";

}


// =====================================================
// MAIN
// =====================================================

int main() {

    cout << fixed << setprecision(6);


    // =================================================
    // CREACIÓN DEL SISTEMA
    // =================================================

    Sistema sistema(1.0);


    // =================================================
    // CREACIÓN DE LAS PARTÍCULAS
    // =================================================

    // Partícula 1: posición (0, 0, 0)
    Particula p1(
        1.0, 100,
        Vector3D(0.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    );

    // Partícula 2: posición (1, 0, 0)
    Particula p2(
        1.0, 100,
        Vector3D(1.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    );

    // Partícula 3: posición (0, 1, 0)
    Particula p3(
        1.0, 100,
        Vector3D(0.0, 1.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    );


    // =================================================
    // AGREGAR PARTÍCULAS AL SISTEMA
    // =================================================

    sistema.agregarParticula(p1);
    sistema.agregarParticula(p2);
    sistema.agregarParticula(p3);


    cout << "========================================" << endl;
    cout << "       SIMULADOR DE TRES CUERPOS" << endl;
    cout << "========================================" << endl;

    cout << "\nCantidad de particulas: "
         << sistema.getCantidad() << endl;


    // =================================================
    // CALCULAR FUERZAS Y ACELERACIONES
    // =================================================

    for (size_t i = 0; i < sistema.getCantidad(); i++) {

        Vector3D fuerza = sistema.calcularFuerzas(i);

        Vector3D aceleracion =
            sistema.calcularAceleraciones(i);


        cout << "\n----------------------------------------" << endl;

        cout << "PARTICULA " << i + 1 << endl;

        cout << "Masa: "
             << sistema.getParticula(i).getMasa() << endl;

        cout << "Posicion: ";

        imprimirVector(
            sistema.getParticula(i).getPosicion()
        );

        cout << "\nFuerza neta: ";

        imprimirVector(fuerza);

        cout << "\nAceleracion: ";

        imprimirVector(aceleracion);

        cout << endl;
    }


    cout << "\n========================================" << endl;
    cout << "           PRUEBA FINALIZADA" << endl;
    cout << "========================================" << endl;

    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;

    Matriz B = {
      {4, 0, 1},
      {-2, 1, 0},
      {-2, 0, 1}
    };
    int a = B.determinante();
    cout << a;

    return 0;
}  




