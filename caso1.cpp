
#include <iostream>
#include <memory>
#include <vector>
#include <string>

#include "Sistema/Sistema.h"
#include "Particulas/Particula.h"
#include "Vector/Vector.h"

#include "Interaccion/Interaccion.h"
#include "Interaccion/GravedadNewton.h"

#include "EDO/Integrador.h"
#include "EDO/Verlet.h"

#include "Animacion/Animacion.h"

//g++ -std=c++23 -O3 caso3.cpp Sistema/Sistema.cpp Particulas/Particula.cpp Vector/Vector.cpp Matriz/Matriz.cpp EDO/EDO.cpp EDO/RK4.cpp EDO/Euler.cpp EDO/Verlet.cpp Animacion/Animacion.cpp Interaccion/GravedadNewton.cpp Colision/Colision.cpp Metodos_numericos/graficadora.cpp -o caso3.exe -lsfml-graphics -lsfml-window -lsfml-system && caso3.exe

using namespace std;

int main() {

    // =============================================
    // CONFIGURACION
    // =============================================

    const double G = 6.67430e-11;

    const double TIEMPO_TOTAL = 31557600.0;
    const int PASOS = 20000;
    const double PASO = TIEMPO_TOTAL / PASOS;

    Sistema sistema;

    // =============================================
    // PARTICULAS
    // Particula(masa, radio, posicion, velocidad)
    // =============================================

    // Sol
    sistema.agregarParticula(Particula(
        1.989e30,
        6.96e8,
        Vector3D(0.0, 0.0, 0.0),
        Vector3D(0.0, 0.0, 0.0)
    ));

    // Tierra
    sistema.agregarParticula(Particula(
        5.972e24,
        6.37e6,
        Vector3D(1.496e11, 0.0, 0.0),
        Vector3D(0.0, 29780.0, 0.0)
    ));

    // Luna
    sistema.agregarParticula(Particula(
        7.342e22,
        1.737e6,
        Vector3D(1.599844e11, 0.0, 0.0),
        Vector3D(0.0, 30802.0, 0.0)
    ));

    // =============================================
    // INTERACCION GRAVITACIONAL
    // =============================================

    sistema.agregarInteraccion(
        make_unique<GravedadNewton>(G)
    );

    // =============================================
    // INTEGRACION
    // =============================================

    Verlet metodo;

    vector<PuntoEDO> trayectoria =
        sistema.simular(
            0.0,
            TIEMPO_TOTAL,
            PASO,
            metodo,
            1.0,
            {}
        );

    cout << "Caso 1: Sol - Tierra - Luna\n";
    cout << "Puntos calculados: " << trayectoria.size() << '\n';

    // =============================================
    // ANIMACION
    // =============================================

    ConfigAnimacion config;

    config.tipo = TipoSimulacion::GRAVEDAD_NEWTON;
    config.titulo = "Sistema Sol - Tierra - Luna";
    config.escala = 0.0f;
    config.pasosPorFrame = 10;
    config.mostrarEstelas = true;
    config.mostrarPanel = true;

    animarSFML(trayectoria, sistema, config);

    return 0;
}
