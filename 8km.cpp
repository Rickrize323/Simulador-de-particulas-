#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>

#include "Sistema/Sistema.h"
#include "Particulas/Particula.h"
#include "Vector/Vector.h"

#include "Interaccion/Interaccion.h"
#include "Interaccion/Resorte.h"
#include "Interaccion/ResorteAncla.h"
#include "Colision/Colision.h"

#include "EDO/Integrador.h"
#include "EDO/RK4.h"
#include "EDO/Euler.h"
#include "EDO/Verlet.h"

#include "Animacion/Animacion.h"

using namespace std;

//g++ -std=c++23 8km.cpp Sistema/Sistema.cpp Particulas/Particula.cpp Vector/Vector.cpp Matriz/Matriz.cpp EDO/EDO.cpp EDO/RK4.cpp EDO/Euler.cpp EDO/Verlet.cpp Animacion/Animacion.cpp Interaccion/GravedadNewton.cpp Interaccion/GravedadUniforme.cpp Interaccion/Resorte.cpp Interaccion/ResorteAncla.cpp Colision/Colision.cpp Metodos_numericos/graficadora.cpp Interaccion/Friccion.cpp -o 8km.exe -lsfml-graphics -lsfml-window -lsfml-system && 8km.exe

// =====================================================
// PROGRAMA PRINCIPAL
// =====================================================

int main() {

    Sistema sistema;
    ConfigAnimacion config;

    vector<PuntoEDO> trayectoria;

    // =================================================
    // PARAMETROS DE LA MALLA
    // =================================================

    constexpr int NX = 10;                // columnas (direccion x)
    constexpr int NY = 10;                // filas (direccion y)
    constexpr double D = 1.0;           
    constexpr double PENDIENTE_Z = 0.0;

    constexpr double masaMalla = 1.0;
    constexpr double radioMalla = 0.15;

    constexpr double k_malla = 80.0;
    constexpr double c_malla = 10.0; // coeficiente de amortiguamiento de la malla (0 = sin perdida de energia)

    constexpr double centroX = (NX - 1) / 2.0;
    constexpr double centroY = (NY - 1) / 2.0;

    constexpr double Lx = 0.0;


    constexpr double masaBola = 5.0;
    constexpr double radioBola = 1.0;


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

    const double LxReal = sqrt(D * D + PENDIENTE_Z * PENDIENTE_Z);

    // =================================================
    // (NX x NY pelotas)
    // =================================================

    vector<vector<int>> idx(NX, vector<int>(NY));

    for (int i = 0; i < NX; ++i) {
        for (int j = 0; j < NY; ++j) {

            double x = (i - centroX) * D;
            double y = (j - centroY) * D;
            double z = PENDIENTE_Z * (i - centroX);

            Vector3D pos(x, y, z);
            Vector3D vel(0.0, 0.0, 0.0);

            idx[i][j] = sistema.getCantidad();
            sistema.agregarParticula(Particula(masaMalla, radioMalla, pos, vel));

            config.radios.push_back(8.0f);
            config.colores.push_back(sf::Color(100, 180, 255));
            config.nombres.push_back("");

            // =========================================
            // ANCLAS DE BORDE
            // =========================================

            if (i == 0) {
                Vector3D anclaIzq(
                    (-1 - centroX) * D,
                    (j - centroY) * D,
                    PENDIENTE_Z * (-1 - centroX)
                );
                sistema.agregarInteraccion(
                    make_unique<ResorteAncla>(idx[i][j], anclaIzq, k_malla, LxReal, c_malla)
                );
            }

            if (i == NX - 1) {
                Vector3D anclaDer(
                    (NX - centroX) * D,
                    (j - centroY) * D,
                    PENDIENTE_Z * (NX - centroX)
                );
                sistema.agregarInteraccion(
                    make_unique<ResorteAncla>(idx[i][j], anclaDer, k_malla, LxReal, c_malla)
                );
            }

            if (j == 0) {
                Vector3D anclaAbajo(
                    (i - centroX) * D,
                    (-1 - centroY) * D,
                    PENDIENTE_Z * (i - centroX)
                );
                sistema.agregarInteraccion(
                    make_unique<ResorteAncla>(idx[i][j], anclaAbajo, k_malla, D, c_malla)
                );
            }

            if (j == NY - 1) {
                Vector3D anclaArriba(
                    (i - centroX) * D,
                    (NY - centroY) * D,
                    PENDIENTE_Z * (i - centroX)
                );
                sistema.agregarInteraccion(
                    make_unique<ResorteAncla>(idx[i][j], anclaArriba, k_malla, D, c_malla)
                );
            }
        }
    }

    // =================================================
    // RESORTES ENTRE VECINOS
    // =================================================

    for (int i = 0; i < NX; ++i) {
        for (int j = 0; j < NY; ++j) {

            if (i + 1 < NX) {
                sistema.agregarInteraccion(
                    make_unique<Resorte>(idx[i][j], idx[i + 1][j], k_malla, LxReal, c_malla)
                );
            }

            if (j + 1 < NY) {
                sistema.agregarInteraccion(
                    make_unique<Resorte>(idx[i][j], idx[i][j + 1], k_malla, D, c_malla)
                );
            }
        }
    }

    // =================================================
    // BOLA PROYECTIL: cae sobre el centro de la malla
    // =================================================

    Vector3D posBola(0.0, 0.0, 15.0);
    Vector3D velBola(0.0, 0.0, -40.0);

    sistema.agregarParticula(Particula(masaBola, radioBola, posBola, velBola));

    config.radios.push_back(20.0f);
    config.colores.push_back(sf::Color(255, 60, 60));
    config.nombres.push_back("Bola");

    // =================================================
    // SIMULACION
    // =================================================

    constexpr double TIEMPO_TOTAL = 200.0;
    constexpr int PASOS = 40000;
    constexpr double PASO = TIEMPO_TOTAL / PASOS;

    cout << "\nCuerpos totales: " << sistema.getCantidad() << '\n';
    cout << "Metodo de integracion: " << nombreMetodo << '\n';
    cout << "\nCalculando trayectoria...\n";

    sistema.activarPiso(0.0);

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
    // CONFIGURACION GRAFICA Y ANIMACION
    // =================================================

    config.tipo = TipoSimulacion::TIRO_PARABOLICO;
    config.titulo = "Malla inclinada en Z golpeada por una pelota";
    config.escala = 60.0f;
    config.pasosPorFrame = 4;
    config.mostrarEstelas = true;
    config.mostrarPanel = true;

    animarSFML(trayectoria, sistema, config);

    return 0;
}