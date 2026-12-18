#include <iostream>
#include <memory>
#include <cmath>
#include <vector>
#include <string>

#include "Sistema/Sistema.h"
#include "Particulas/Particula.h"
#include "Vector/Vector.h"

#include "Interaccion/Interaccion.h"
#include "Interaccion/GravedadNewton.h"

#include "EDO/Integrador.h"
#include "EDO/RK4.h"
#include "EDO/Euler.h"
#include "EDO/Verlet.h"

#include "Animacion/Animacion.h"

using namespace std;

//g++ -std=c++23 -O3 anillos.cpp Particulas\Particula.cpp Matriz\Matriz.cpp Vector\Vector.cpp Sistema\Sistema.cpp EDO\EDO.cpp EDO\RK4.cpp EDO\Euler.cpp EDO\Verlet.cpp Animacion\Animacion.cpp Interaccion\Gravedadnewton.cpp Colision\Colision.cpp -o mmm.exe -lsfml-graphics -lsfml-window -lsfml-system && mmm.exe

// =====================================================
// PROGRAMA PRINCIPAL
// =====================================================

int main() {

    Sistema sistema;
    ConfigAnimacion config;

    vector<PuntoEDO> trayectoria;

    // constexpr double G = 1.0;
    constexpr double G = 6.674e-11;
    constexpr double PI = 3.14159265358979323846;
    constexpr double ANIO = 3.156e7;

    constexpr double PASO = 5000.0;


    cout << "\nSimulacion: Anillos de asteroides\n";


    // =================================================
    // SELECCION DE METODO DE INTEGRACION
    // =================================================

    int opcion = 0;
    string nombreMetodo;

    cout << "\nElige el metodo de integracion:\n";
    cout << "1. RK4\n";
    cout << "2. Euler\n";
    cout << "3. Verlet\n";
    cout << "Opcion: ";
    cin >> opcion;

    unique_ptr<Integrador> metodo;

    switch(opcion) {
        case 1: metodo = make_unique<RK4>();    nombreMetodo = "RK4";    break;
        case 2: metodo = make_unique<Euler>();  nombreMetodo = "Euler";  break;
        case 3: metodo = make_unique<Verlet>(); nombreMetodo = "Verlet"; break;
        default:
            cout << "Opcion invalida, usando RK4 por defecto.\n";
            metodo = make_unique<RK4>();
            nombreMetodo = "RK4";
    }


// =================================================
    // SOL
    // =================================================

    sistema.agregarParticula(Particula(
        1.989e30, 6.957e8,
        Vector3D(0.0, 0.0, 0.0),
        Vector3D(10000.0, 0.0, 0.0)
    ));

    config.radios.push_back(18.0f);
    config.colores.push_back(sf::Color(255, 220, 80));
    config.nombres.push_back("Sol");


    // =================================================
    // MERCURIO
    // =================================================

    sistema.agregarParticula(Particula(
        3.301e23, 2.4397e6,
        Vector3D(5.79e10, 0.0, 0.0),
        Vector3D(0.0, 47870.0, 0.0)
    ));

    config.radios.push_back(5.0f);
    config.colores.push_back(sf::Color(180, 180, 190));
    config.nombres.push_back("Mercurio");


    // =================================================
    // VENUS
    // =================================================

    sistema.agregarParticula(Particula(
        4.87e24, 6.0518e6,
        Vector3D(1.08e11, 0.0, 0.0),
        Vector3D(0.0, 35020.0, 0.0)
    ));

    config.radios.push_back(7.0f);
    config.colores.push_back(sf::Color(255, 200, 120));
    config.nombres.push_back("Venus");


    // =================================================
    // TIERRA
    // =================================================

    sistema.agregarParticula(Particula(
        5.9722e24, 6.371e6,
        Vector3D(1.496e11, 0.0, 0.0),
        Vector3D(0.0, 29780.0, 0.0)
    ));

    config.radios.push_back(8.0f);
    config.colores.push_back(sf::Color(80, 160, 255));
    config.nombres.push_back("Tierra");


    // =================================================
    // MARTE
    // =================================================

    sistema.agregarParticula(Particula(
        6.417e23, 3.3895e6,
        Vector3D(2.279e11, 0.0, 0.0),
        Vector3D(0.0, 24070.0, 0.0)
    ));

    config.radios.push_back(6.0f);
    config.colores.push_back(sf::Color(220, 100, 60));
    config.nombres.push_back("Marte");


    // =================================================
    // JUPITER
    // =================================================

    sistema.agregarParticula(Particula(
        1.989e30 / 2, 6.9911e7,
        Vector3D(7.785e11, 0.0, 0.0),
        Vector3D(0.0, 13070.0, 0.0)
    ));

    config.radios.push_back(16.0f);
    config.colores.push_back(sf::Color(200, 150, 100));
    config.nombres.push_back("Jupiter");


    // =================================================
    // SATURNO
    // =================================================

    sistema.agregarParticula(Particula(
        5.683e26, 5.8232e7,
        Vector3D(1.4335e12, 0.0, 0.0),
        Vector3D(0.0, 9680.0, 0.0)
    ));

    config.radios.push_back(14.0f);
    config.colores.push_back(sf::Color(230, 200, 140));
    config.nombres.push_back("Saturno");


    // =================================================
    // URANO
    // =================================================

    sistema.agregarParticula(Particula(
        8.681e25, 2.5362e7,
        Vector3D(2.8725e12, 0.0, 0.0),
        Vector3D(0.0, 6800.0, 0.0)
    ));

    config.radios.push_back(10.0f);
    config.colores.push_back(sf::Color(150, 220, 230));
    config.nombres.push_back("Urano");


    // =================================================
    // NEPTUNO
    // =================================================

    sistema.agregarParticula(Particula(
        1.024e26, 2.4622e7,
        Vector3D(4.4951e12, 0.0, 0.0),
        Vector3D(0.0, 5430.0, 0.0)
    ));

    config.radios.push_back(10.0f);
    config.colores.push_back(sf::Color(60, 100, 200));
    config.nombres.push_back("Neptuno");



    // =================================================
    // INTERACCIONES
    // =================================================

    sistema.agregarInteraccion(
        make_unique<GravedadNewton>(G)
    );


    // =================================================
    // SIMULACION
    // =================================================

    cout << "\nCuerpos totales: " << sistema.getCantidad() << '\n';
    cout << "Metodo de integracion: " << nombreMetodo << '\n';
    cout << "Constante gravitacional: " << G << '\n';
    cout << "Paso de integracion: " << PASO << '\n';

    cout << "\nCalculando trayectoria...\n";

    trayectoria = sistema.simular(
        0.0,
        25.0 * ANIO,
        5000,
        *metodo,
        1.0,
        {}
    );


    // =================================================
    // CONFIGURACION GRAFICA
    // =================================================

    config.tipo = TipoSimulacion::GRAVEDAD_NEWTON;

    config.titulo = "Sistema de anillos de asteroides";

    config.escala = 1.0e-10f;

    config.pasosPorFrame = 4;

    config.mostrarEstelas = true;
    config.mostrarPanel = true;


    // =================================================
    // ANIMACION
    // =================================================

    cout << "\nSimulacion calculada correctamente.\n";
    cout << "Abriendo ventana grafica...\n";

    animarSFML(
        trayectoria,
        sistema,
        config
    );

    return 0;
}