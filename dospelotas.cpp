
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

#include "Metodos_numericos/graficadora.h"

using namespace std;

//g++ -std=c++23 -O3 dospelotas.cpp Sistema/Sistema.cpp Particulas/Particula.cpp Vector/Vector.cpp Matriz/Matriz.cpp EDO/EDO.cpp EDO/RK4.cpp EDO/Euler.cpp EDO/Verlet.cpp Animacion/Animacion.cpp Interaccion/GravedadUniforme.cpp Interaccion/Resorte.cpp Interaccion/ResorteAncla.cpp Colision/Colision.cpp Metodos_numericos/graficadora.cpp -o dospelotas.exe -lsfml-graphics -lsfml-window -lsfml-system && dospelotas.exe

// =====================================================
// PROGRAMA PRINCIPAL
// =====================================================

int main() {

    Sistema sistema;
    ConfigAnimacion config;

    vector<PuntoEDO> trayectoria;

    constexpr double k = 1.0;
    constexpr double longitudNatural = 0;

    constexpr double TIEMPO_TOTAL = 2.0;
    constexpr double PASO = 0.1;
    constexpr int PASOS = static_cast<int>(TIEMPO_TOTAL / PASO);

    cout << "\nSimulador dos pelotas conectadas por un resorte\n";

    // =================================================
    // SELECCION DEL METODO DE INTEGRACION
    // =================================================

    string nombreMetodo;

    unique_ptr<Integrador> metodo;

    metodo = make_unique<RK4>();
    nombreMetodo = "RK4";

    // =================================================
    // PARTICULA A
    // =================================================

    sistema.agregarParticula(Particula(
        1, 1e-12,
        Vector3D(0.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(5.0f);
    config.colores.push_back(sf::Color(255, 220, 80));
    config.nombres.push_back("A");

    // =================================================
    // PARTICULA B
    // =================================================

    sistema.agregarParticula(Particula(
        1, 1e-12,
        Vector3D(1.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    config.radios.push_back(5.0f);
    config.colores.push_back(sf::Color(80, 160, 255));
    config.nombres.push_back("B");

    // =================================================
    // INTERACCIONES
    // =================================================

    sistema.agregarInteraccion(
        make_unique<Resorte>(
            0, 1, k, longitudNatural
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
    cout << "Intervalos: " << PASOS << '\n';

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
    // EXPORTAR TRAYECTORIA
    // =================================================

    exportarCSV(trayectoria, "trayectoria.csv");

    // =================================================
    // VECTORES PARA LAS GRAFICAS
    // =================================================

    vector<Graficadora::Punto2D> puntosEnergia;
    vector<Graficadora::Punto2D> puntosMovimiento1;
    vector<Graficadora::Punto2D> puntosMovimiento2;

    puntosEnergia.reserve(trayectoria.size());
    puntosMovimiento1.reserve(trayectoria.size());
    puntosMovimiento2.reserve(trayectoria.size());

    // =================================================
    // EXTRAER DATOS DE LA TRAYECTORIA
    // =================================================

    for (const auto& n : trayectoria) {

        // ---------------------------------------------
        // ENERGIA TOTAL
        // ---------------------------------------------

        double energia = sistema.calcularEnergiaTotal(n.y);

        puntosEnergia.emplace_back(n.t, energia);

        // ---------------------------------------------
        // POSICION X DE CADA PARTICULA
        // ---------------------------------------------

        double x1 = n.y[0];
        double x2 = n.y[6];

        puntosMovimiento1.emplace_back(n.t, x1);
        puntosMovimiento2.emplace_back(n.t, x2);
    }

    // =================================================
    // GRAFICA DE ENERGIA
    // =================================================

    Graficadora graficadoraEnergia;

    graficadoraEnergia.setTitulo("Conservacion de energia");
    graficadoraEnergia.setXLabel("Tiempo (s)");
    graficadoraEnergia.setYLabel("Energia total");

    graficadoraEnergia.agregarCurva2D(
        "Energia total",
        puntosEnergia,
        "red"
    );

    graficadoraEnergia.graficar(
        "energia.plt",
        "energia"
    );

    // =================================================
    // GRAFICA DE POSICION X
    // =================================================

    Graficadora graficadoraX;

    graficadoraX.setTitulo("Posicion X de las particulas");
    graficadoraX.setXLabel("Tiempo (s)");
    graficadoraX.setYLabel("Posicion X (m)");

    graficadoraX.agregarCurva2D(
        "Particula A",
        puntosMovimiento1,
        "red"
    );

    graficadoraX.agregarPuntos2D(
        "Particula A",
        puntosMovimiento1,
        "red"
    );

    graficadoraX.agregarPuntos2D(
        "Particula B",
        puntosMovimiento2,
        "blue"
    );

    graficadoraX.agregarCurva2D(
        "Particula B",
        puntosMovimiento2,
        "blue"
    );

    graficadoraX.graficar(
        "posicion_x.plt",
        "posicion_x"
    );

    // =================================================
    // CONFIGURACION GRAFICA
    // =================================================

    config.tipo = TipoSimulacion::RESORTES;

    config.titulo = "Problema examen";

    config.escala = 100.0f;

    config.pasosPorFrame = 4;

    config.mostrarEstelas = false;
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
