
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

    const double TIEMPO_TOTAL = 6.3259;
    const int PASOS = 10000;
    const double PASO = TIEMPO_TOTAL / PASOS;

    Sistema sistema;

    // =============================================
    // PARTICULAS
    // =============================================

    // Particula 1
    sistema.agregarParticula(Particula(
        1.0,
        0.04,
        Vector3D(-0.97000436, 0.24308753, 0.0),
        Vector3D(0.466203685, 0.43236573, 0.0)
    ));

    // Particula 2
    sistema.agregarParticula(Particula(
        1.0,
        0.04,
        Vector3D(0.97000436, -0.24308753, 0.0),
        Vector3D(0.466203685, 0.43236573, 0.0)
    ));

    // Particula 3
    sistema.agregarParticula(Particula(
        1.0,
        0.04,
        Vector3D(0.0, 0.0, 0.0),
        Vector3D(-0.93240737, -0.86473146, 0.0)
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

    cout << "Caso 2: Figura en ocho\n";
    cout << "Puntos calculados: " << trayectoria.size() << '\n';

    // =============================================
    // ANIMACION
    // =============================================

    ConfigAnimacion config;

    config.tipo = TipoSimulacion::GRAVEDAD_NEWTON;
    config.titulo = "Tres cuerpos - Figura en ocho";
    config.escala = 0.0f;
    config.pasosPorFrame = 4;
    config.mostrarEstelas = true;
    config.mostrarPanel = true;

    animarSFML(trayectoria, sistema, config);

    return 0;
}
