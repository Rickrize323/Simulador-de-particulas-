#include <iostream>
#include <memory>
#include <vector>
#include <string>

#include "Sistema/Sistema.h"
#include "Particulas/Particula.h"
#include "Vector/Vector.h"

#include "Interaccion/Interaccion.h"
#include "Interaccion/GravedadUniforme.h"

#include "EDO/Integrador.h"
#include "EDO/RK4.h"
#include "EDO/Euler.h"
#include "EDO/Verlet.h"

#include "Animacion/Animacion.h"

using namespace std;

// g++ -std=c++23 pruebas_con_piso.cpp Sistema/Sistema.cpp Particulas/Particula.cpp Vector/Vector.cpp Matriz/Matriz.cpp EDO/EDO.cpp EDO/RK4.cpp EDO/Euler.cpp EDO/Verlet.cpp Animacion/Animacion.cpp Interaccion/GravedadNewton.cpp Interaccion/GravedadUniforme.cpp Interaccion/Resorte.cpp Interaccion/ResorteAncla.cpp Colision/Colision.cpp Metodos_numericos/graficadora.cpp Interaccion/Friccion.cpp -o pruebas_con_piso.exe -lsfml-graphics -lsfml-window -lsfml-system && pruebas_con_piso.exe

// =====================================================
// PROGRAMA PRINCIPAL: pelota en caida libre con piso
// =====================================================

int main() {

    Sistema sistema;
    ConfigAnimacion config;

    vector<PuntoEDO> trayectoria;

    // =================================================
    // PARAMETROS
    // =================================================

    constexpr double masaBola = 1.0;
    constexpr double radioBola = 0.3;

    constexpr double alturaInicial = 10.0;   // z inicial del centro de la bola (m)
    constexpr double gravedad = -9.81;       // aceleracion en z (m/s^2)
    constexpr double restitucion = 0.8;      // 1 = rebote perfecto, 0 = no rebota
    constexpr double zPiso = 0.0;            // altura del piso

    // =================================================
    // METODO DE INTEGRACION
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

    switch (opcion) {
        case 1:
            metodo = make_unique<RK4>();
            nombreMetodo = "RK4";
            break;

        case 2:
            metodo = make_unique<Euler>();
            nombreMetodo = "Euler";
            break;

        case 3:
            metodo = make_unique<Verlet>();
            nombreMetodo = "Verlet";
            break;

        default:
            cout << "Opcion invalida, usando RK4 por defecto.\n";
            metodo = make_unique<RK4>();
            nombreMetodo = "RK4";
            break;
    }

    // =================================================
    // BOLA
    // =================================================

    Vector3D posBola(0.0, 0.0, alturaInicial);
    Vector3D velBola(3.0, 1.5, 0.0);

    sistema.agregarParticula(Particula(masaBola, radioBola, posBola, velBola));

    config.radios.push_back(12.0f);
    config.colores.push_back(sf::Color(255, 60, 60));
    config.nombres.push_back("Bola");

    // =================================================
    // FUERZAS Y PISO
    // =================================================

    sistema.agregarInteraccion(
        make_unique<GravedadUniforme>(Vector3D(0.0, 0.0, gravedad))
    );

    sistema.activarPiso(zPiso);

    sistema.agregarPared( 1.0,  0.0, 0.0, -5.0);  // pared en x = -5
    sistema.agregarPared(-1.0,  0.0, 0.0, -5.0);  // pared en x = +5
    sistema.agregarPared( 0.0,  1.0, 0.0, -5.0);  // pared en y = -5
    sistema.agregarPared( 0.0, -1.0, 0.0, -5.0);  // pared en y = +5

    // =================================================
    // SIMULACION
    // =================================================

    constexpr double TIEMPO_TOTAL = 10.0;
    constexpr int PASOS = 10000;               // dt = 0.001 s
    constexpr double PASO = TIEMPO_TOTAL / PASOS;

    cout << "\nCuerpos totales: " << sistema.getCantidad() << '\n';
    cout << "Metodo de integracion: " << nombreMetodo << '\n';
    cout << "\nCalculando trayectoria...\n";

    trayectoria = sistema.simular(
        0.0,
        TIEMPO_TOTAL,
        PASO,
        *metodo,
        restitucion,
        {}
    );

    cout << "Tamano trayectoria: " << trayectoria.size() << '\n';

    // =================================================
    // ANIMACION
    // =================================================

    config.tipo = TipoSimulacion::GENERICA;
    config.titulo = "Caida libre con piso";
    config.escala = 30.0f;
    config.pasosPorFrame = 2;
    config.mostrarEstelas = true;
    config.mostrarPanel = true;
    config.mostrarPiso = true;
    config.zPiso = zPiso;
    config.tamanoPiso = 8.0;
    config.pitchInicial = 1.1;   // vista casi de lado para ver la caida

    animarSFML(trayectoria, sistema, config);

    return 0;
}