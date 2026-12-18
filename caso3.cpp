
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

using namespace std;

int main() {

    // =============================================
    // CONFIGURACION
    // =============================================

    const double G = 1.0;

    const double TIEMPO_TOTAL = 300.0;
    const int PASOS = 30000;
    const double PASO = TIEMPO_TOTAL / PASOS;

    Sistema sistema;

    // =============================================
    // PARTICULAS
    // Solucion triangular de Lagrange
    // Distancia inicial entre particulas = 8
    // =============================================

    // Particula 1
    sistema.agregarParticula(Particula(
        1.0,
        0.06,
        Vector3D(0.0, 4.61880215, 0.0),
        Vector3D(-0.35355339, -0.04082483, 0.0)
    ));

    // Particula 2
    sistema.agregarParticula(Particula(
        0.8,
        0.05,
        Vector3D(-4.0, -2.30940108, 0.0),
        Vector3D(0.17677670, -0.34701105, 0.0)
    ));

    // Particula 3
    sistema.agregarParticula(Particula(
        1.2,
        0.07,
        Vector3D(4.0, -2.30940108, 0.0),
        Vector3D(0.17677670, 0.26536139, 0.0)
    ));

    // =============================================
    // INTERACCION GRAVITACIONAL
    // =============================================

    sistema.agregarInteraccion(
        make_unique<GravedadNewton>(G)
    );

    // =============================================
    // INTEGRACION NUMERICA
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

    cout << "Caso 3: Sistema triangular de Lagrange\n";
    cout << "Puntos calculados: " << trayectoria.size() << '\n';
    cout << "Distancia inicial entre particulas: 8 unidades\n";
    cout << "Metodo numerico: Verlet\n";

    // =============================================
    // ANIMACION
    // =============================================

    ConfigAnimacion config;

    config.tipo = TipoSimulacion::GRAVEDAD_NEWTON;
    config.titulo = "Caso 3 - Sistema triangular de Lagrange";
    config.escala = 0.0f;
    config.pasosPorFrame = 5;
    config.mostrarEstelas = true;
    config.mostrarPanel = true;

    animarSFML(trayectoria, sistema, config);

    return 0;
}
