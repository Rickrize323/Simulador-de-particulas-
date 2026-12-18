#include <iostream>
#include <memory>
#include <vector>
#include <string>

#include "Sistema/Sistema.h"
#include "Particulas/Particula.h"
#include "Vector/Vector.h"

#include "Interaccion/Interaccion.h"
#include "Interaccion/Resorte.h"
#include "Interaccion/ResorteAncla.h"

#include "EDO/Integrador.h"
#include "EDO/RK4.h"
#include "EDO/Euler.h"
#include "EDO/Verlet.h"

#include "Animacion/Animacion.h"

using namespace std;

//g++ -std=c++23 resortis.cpp Sistema/Sistema.cpp Particulas/Particula.cpp Vector/Vector.cpp Matriz/Matriz.cpp EDO/EDO.cpp EDO/RK4.cpp EDO/Euler.cpp EDO/Verlet.cpp Animacion/Animacion.cpp Interaccion/GravedadNewton.cpp Interaccion/GravedadUniforme.cpp Interaccion/Resorte.cpp Interaccion/ResorteAncla.cpp Colision/Colision.cpp -o simulador.exe -lsfml-graphics -lsfml-window -lsfml-system

// =====================================================
// PROGRAMA PRINCIPAL
// =====================================================

int main() {

    Sistema sistema;
    ConfigAnimacion config;

    vector<PuntoEDO> trayectoria;

    constexpr double k = 50.0;
    constexpr double longitudNatural = 3.0;

    constexpr double TIEMPO_TOTAL = 60.0;
    constexpr int PASOS = 5000;
    constexpr double PASO = TIEMPO_TOTAL / PASOS;

    cout << "\nSimulacion: ancla - resorte - A - resorte - B - resorte - ancla\n";

    // =================================================
    // SELECCION DEL METODO DE INTEGRACION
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
    // ANCLAS (PUNTOS FIJOS, NO SON PARTICULAS)
    // =================================================

    Vector3D anclaIzquierda(-5.0, 0.0, 0.0);
    Vector3D anclaDerecha(5.0, 0.0, 0.0);
    Vector3D anclaArriba(0.0, 5.0, 0.0);
    Vector3D anclaAbajo(0.0, -5.0, 0.0);
    Vector3D anclaCentro(0.0, 0.0, 0.0);

    // =================================================
    // PARTICULA A
    // =================================================

    sistema.agregarParticula(Particula(
        10.0, 0.5,
        Vector3D(-3.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(14.0f);
    config.colores.push_back(sf::Color(255, 220, 80));
    config.nombres.push_back("A");

    // =================================================
    // PARTICULA B
    // =================================================

    sistema.agregarParticula(Particula(
        10.0, 0.5,
        Vector3D(3.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(14.0f);
    config.colores.push_back(sf::Color(80, 160, 255));
    config.nombres.push_back("B");

    // =================================================
    // PARTICULA C
    // =================================================

    sistema.agregarParticula(Particula(
        10.0, 0.5,
        Vector3D(0.0, 3.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(14.0f);
    config.colores.push_back(sf::Color(80, 160, 255));
    config.nombres.push_back("C");

    // =================================================
    // PARTICULA D
    // =================================================

    sistema.agregarParticula(Particula(
        10.0, 0.5,
        Vector3D(0.0, -3.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(14.0f);
    config.colores.push_back(sf::Color(80, 160, 255));
    config.nombres.push_back("D");

    // =================================================
    // INTERACCIONES: ANCLA - A - RESORTE - B - ANCLA
    // =================================================

    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            0, anclaIzquierda, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<Resorte>(
            0, 2, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<Resorte>(
            0, 3, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            1, anclaDerecha, k, longitudNatural
        )
    );
    
    sistema.agregarInteraccion(
        make_unique<Resorte>(
            1, 3, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<Resorte>(
            1, 2, k, longitudNatural
        )
    );
    
    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            2, anclaArriba, k, longitudNatural
        )
    );
    
    sistema.agregarInteraccion(
        make_unique<Resorte>(
            2, 1, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            3, anclaAbajo, k, longitudNatural
        )
    );

    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            0, anclaCentro, k, longitudNatural
        )
    );
    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            1, anclaCentro, k, longitudNatural
        )
    );
    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            2, anclaCentro, k, longitudNatural
        )
    );
    sistema.agregarInteraccion(
        make_unique<ResorteAncla>(
            3, anclaCentro, k, longitudNatural
        )
    );

    // =================================================
    // SIMULACION
    // =================================================

    cout << "\nCuerpos totales: " << sistema.getCantidad() << '\n';
    cout << "Metodo de integracion: " << nombreMetodo << '\n';
    cout << "Constante de resorte: " << k << '\n';
    cout << "Longitud natural: " << longitudNatural << '\n';
    cout << "Paso de integracion: " << PASO << '\n';

    cout << "\nCalculando trayectoria...\n";

    trayectoria = sistema.simular(
        0.0,
        TIEMPO_TOTAL,
        PASO,
        *metodo,
        1.0,
        {}
    );

    cout << "Tamano trayectoria: " << trayectoria.size() << '\n';

    // =================================================
    // CONFIGURACION GRAFICA
    // =================================================

    config.tipo = TipoSimulacion::RESORTES;

    config.titulo = "Cadena ancla - A - B - ancla";

    config.escala = 100.0f;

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