#include "Animacion.h"
#include "../Sistema/Sistema.h"
#include "../Interaccion/Interaccion.h"

#include <cmath>
#include <string>
#include <algorithm>
#include <random>
#include <optional>
#include <cstdint>
#include <limits>
#include <cstdio>
#include <iostream>
#include <vector>

// =====================================================
// CONFIGURACION DE LA VENTANA
// =====================================================

static unsigned ANCHO = 1100;
static unsigned ALTO = 900;

// =====================================================
// ESTRUCTURAS AUXILIARES
// =====================================================

struct Estrella {
    sf::CircleShape forma;
    float brillo;
};

struct PuntoEstela {
    double x;
    double y;
    double z;
};

// =====================================================
// FUNCIONES AUXILIARES
// =====================================================

void dibujarTexto(
    sf::RenderWindow& ventana,
    sf::Font& fuente,
    const std::string& contenido,
    unsigned tamano,
    sf::Vector2f posicion,
    sf::Color color = sf::Color::White
) {
    sf::Text texto(fuente, contenido, tamano);
    texto.setPosition(posicion);
    texto.setFillColor(color);

    ventana.draw(texto);
}

void dibujarEtiqueta(
    sf::RenderWindow& ventana,
    sf::Font& fuente,
    const std::string& contenido,
    sf::Vector2f posicion,
    sf::Color color
) {
    sf::Text texto(fuente, contenido, 12);
    texto.setPosition({posicion.x + 14.0f, posicion.y - 10.0f});
    texto.setFillColor(color);
    texto.setOutlineColor(sf::Color::Black);
    texto.setOutlineThickness(2.0f);

    ventana.draw(texto);
}

// =====================================================
// PROYECCION 3D (CAMARA ORBITAL, ORTOGRAFICA)
// =====================================================

sf::Vector2f proyectarPunto(
    double x, double y, double z,
    double camX, double camY, double camZ,
    double yaw, double pitch,
    double escalaZoom
) {
    double rx = x - camX;
    double ry = y - camY;
    double rz = z - camZ;

    double x1 =  rx * std::cos(yaw) + ry * std::sin(yaw);
    double y1 = -rx * std::sin(yaw) + ry * std::cos(yaw);
    double z1 =  rz;

    double x2 = x1;
    double y2 = y1 * std::cos(pitch) + z1 * std::sin(pitch);
    // z2 = -y1*sin(pitch) + z1*cos(pitch);  // por si luego se quiere ordenar por profundidad o dar perspectiva

    double pantallaX = static_cast<double>(ANCHO) / 2.0 + x2 * escalaZoom;
    double pantallaY = static_cast<double>(ALTO)  / 2.0 - y2 * escalaZoom;

    return { static_cast<float>(pantallaX), static_cast<float>(pantallaY) };
}

// =====================================================
// GENERAR ESTRELLAS
// =====================================================

std::vector<Estrella> generarEstrellas() {

    std::vector<Estrella> estrellas;

    std::mt19937 generador(std::random_device{}());

    std::uniform_real_distribution<float> posX(0, ANCHO);
    std::uniform_real_distribution<float> posY(0, ALTO);
    std::uniform_real_distribution<float> brillo(0.3f, 1.0f);
    std::uniform_real_distribution<float> radio(0.5f, 2.0f);

    for (int i = 0; i < 180; i++) {

        Estrella e;

        float r = radio(generador);

        e.forma.setRadius(r);
        e.forma.setPosition({posX(generador), posY(generador)});

        e.brillo = brillo(generador);

        std::uint8_t intensidad =
            static_cast<std::uint8_t>(255 * e.brillo);

        e.forma.setFillColor(
            sf::Color(intensidad, intensidad, intensidad)
        );

        estrellas.push_back(e);
    }

    return estrellas;
}

// =====================================================
// FONDOS
// =====================================================

void dibujarEspacio(
    sf::RenderWindow& ventana,
    const std::vector<Estrella>& estrellas
) {
    ventana.clear(sf::Color(5, 7, 18));

    for (const auto& e : estrellas) {
        ventana.draw(e.forma);
    }
}

void dibujarCielo(sf::RenderWindow& ventana) {

    ventana.clear(sf::Color(110, 175, 230));

    sf::CircleShape sol(45);
    sol.setPosition({ANCHO - 150.0f, 80.0f});
    sol.setFillColor(sf::Color(255, 225, 100));
    ventana.draw(sol);

    for (int i = 0; i < 3; i++) {

        float x = 120.0f + i * 330.0f;
        float y = 130.0f + (i % 2) * 70.0f;

        sf::CircleShape nube1(27);
        sf::CircleShape nube2(35);
        sf::CircleShape nube3(27);

        nube1.setPosition({x, y});
        nube2.setPosition({x + 25, y - 15});
        nube3.setPosition({x + 55, y});

        nube1.setFillColor(sf::Color(245, 245, 245));
        nube2.setFillColor(sf::Color(245, 245, 245));
        nube3.setFillColor(sf::Color(245, 245, 245));

        ventana.draw(nube1);
        ventana.draw(nube2);
        ventana.draw(nube3);
    }

    sf::RectangleShape suelo({(float)ANCHO, 150.0f});
    suelo.setPosition({0, ALTO - 150.0f});
    suelo.setFillColor(sf::Color(70, 150, 75));
    ventana.draw(suelo);

    sf::RectangleShape linea({(float)ANCHO, 3.0f});
    linea.setPosition({0, ALTO - 150.0f});
    linea.setFillColor(sf::Color(40, 100, 45));
    ventana.draw(linea);
}

void dibujarLaboratorio(sf::RenderWindow& ventana) {

    ventana.clear(sf::Color(18, 24, 38));

    for (int x = 0; x < ANCHO; x += 50) {

        sf::RectangleShape linea({1.0f, (float)ALTO});
        linea.setPosition({(float)x, 0});
        linea.setFillColor(sf::Color(45, 60, 80));

        ventana.draw(linea);
    }

    for (int y = 0; y < ALTO; y += 50) {

        sf::RectangleShape linea({(float)ANCHO, 1.0f});
        linea.setPosition({0, (float)y});
        linea.setFillColor(sf::Color(45, 60, 80));

        ventana.draw(linea);
    }

    sf::RectangleShape piso({(float)ANCHO, 8.0f});
    piso.setPosition({0, ALTO - 100.0f});
    piso.setFillColor(sf::Color(130, 140, 155));

    ventana.draw(piso);
}

void dibujarTaller(sf::RenderWindow& ventana) {

    ventana.clear(sf::Color(25, 30, 42));

    sf::RectangleShape pared({(float)ANCHO, ALTO - 150.0f});
    pared.setFillColor(sf::Color(35, 45, 60));
    ventana.draw(pared);

    sf::RectangleShape piso({(float)ANCHO, 150.0f});
    piso.setPosition({0, ALTO - 150.0f});
    piso.setFillColor(sf::Color(65, 70, 75));
    ventana.draw(piso);

    for (int x = 0; x < ANCHO; x += 80) {

        sf::RectangleShape linea({2.0f, 150.0f});
        linea.setPosition({(float)x, ALTO - 150.0f});
        linea.setFillColor(sf::Color(90, 95, 100));

        ventana.draw(linea);
    }
}

void dibujarPista(sf::RenderWindow& ventana) {

    ventana.clear(sf::Color(25, 28, 35));

    sf::RectangleShape pista({(float)ANCHO, 250.0f});
    pista.setPosition({0, ALTO - 250.0f});
    pista.setFillColor(sf::Color(65, 70, 78));
    ventana.draw(pista);

    sf::RectangleShape limiteSuperior({(float)ANCHO, 5.0f});
    limiteSuperior.setPosition({0, ALTO - 250.0f});
    limiteSuperior.setFillColor(sf::Color(220, 220, 220));
    ventana.draw(limiteSuperior);

    sf::RectangleShape limiteInferior({(float)ANCHO, 5.0f});
    limiteInferior.setPosition({0, ALTO - 5.0f});
    limiteInferior.setFillColor(sf::Color(220, 220, 220));
    ventana.draw(limiteInferior);

    for (int x = 0; x < ANCHO; x += 100) {

        sf::RectangleShape marca({45.0f, 4.0f});
        marca.setPosition({(float)x, ALTO - 125.0f});
        marca.setFillColor(sf::Color(220, 220, 220));

        ventana.draw(marca);
    }
}

void dibujarGenerico(sf::RenderWindow& ventana) {

    ventana.clear(sf::Color(15, 18, 28));

    for (int x = 0; x < ANCHO; x += 50) {

        sf::RectangleShape linea({1.0f, (float)ALTO});
        linea.setPosition({(float)x, 0});
        linea.setFillColor(sf::Color(35, 40, 55));

        ventana.draw(linea);
    }

    for (int y = 0; y < ALTO; y += 50) {

        sf::RectangleShape linea({(float)ANCHO, 1.0f});
        linea.setPosition({0, (float)y});
        linea.setFillColor(sf::Color(35, 40, 55));

        ventana.draw(linea);
    }
}

void dibujarEscenario(
    sf::RenderWindow& ventana,
    TipoSimulacion tipo,
    const std::vector<Estrella>& estrellas
) {
    switch (tipo) {

        case TipoSimulacion::GRAVEDAD_NEWTON:
            dibujarEspacio(ventana, estrellas);
            break;

        case TipoSimulacion::CAIDA_LIBRE:
            dibujarCielo(ventana);
            break;

        case TipoSimulacion::TIRO_PARABOLICO:
            dibujarCielo(ventana);
            break;

        case TipoSimulacion::AMORTIGUAMIENTO:
            dibujarLaboratorio(ventana);
            break;

        case TipoSimulacion::RESORTES:
            dibujarTaller(ventana);
            break;

        case TipoSimulacion::COLISIONES:
            dibujarPista(ventana);
            break;

        case TipoSimulacion::GENERICA:
        default:
            dibujarGenerico(ventana);
            break;
    }
}


// =====================================================
// DIBUJAR PAREDES
// =====================================================

void dibujarParedes(
    sf::RenderWindow& ventana,
    const std::vector<sf::Vector2f>& puntos
) {
    if (puntos.size() < 2)
        return;

    sf::VertexArray lineas(sf::PrimitiveType::LineStrip);

    for (const auto& p : puntos) {
        lineas.append(sf::Vertex(p, sf::Color(200, 200, 200)));
    }

    ventana.draw(lineas);
}

// =====================================================
// DIBUJAR RESORTE
// =====================================================

void dibujarResorte(
    sf::RenderWindow& ventana,
    sf::Vector2f p1,
    sf::Vector2f p2
) {
    const int segmentos = 24;
    const float amplitud = 12.0f;

    sf::Vector2f direccion = p2 - p1;

    float longitud = std::sqrt(
        direccion.x * direccion.x +
        direccion.y * direccion.y
    );

    if (longitud < 1.0f)
        return;

    sf::Vector2f normal(
        -direccion.y / longitud,
        direccion.x / longitud
    );

    sf::VertexArray resorte(sf::PrimitiveType::LineStrip);

    for (int i = 0; i <= segmentos; i++) {

        float t = static_cast<float>(i) / segmentos;

        sf::Vector2f punto = p1 + direccion * t;

        if (i != 0 && i != segmentos) {

            float desplazamiento =
                (i % 2 == 0 ? amplitud : -amplitud);

            punto += normal * desplazamiento;
        }

        resorte.append(
            sf::Vertex(punto, sf::Color(255, 210, 80))
        );
    }

    ventana.draw(resorte);
}

// =====================================================
// DIBUJAR ANCLA DEL RESORTE
// =====================================================

void dibujarAncla(
    sf::RenderWindow& ventana,
    sf::Vector2f posicion
) {
    sf::CircleShape soporte(5.0f);

    soporte.setOrigin({5.0f, 5.0f});
    soporte.setPosition(posicion);
    soporte.setFillColor(sf::Color(180, 180, 190));
    soporte.setOutlineThickness(1.5f);
    soporte.setOutlineColor(sf::Color::White);

    ventana.draw(soporte);

    sf::VertexArray base(sf::PrimitiveType::Lines);

    base.append(sf::Vertex(
        {posicion.x - 12.0f, posicion.y + 8.0f},
        sf::Color(180, 180, 190)
    ));

    base.append(sf::Vertex(
        {posicion.x + 12.0f, posicion.y + 8.0f},
        sf::Color(180, 180, 190)
    ));

    ventana.draw(base);
}

// =====================================================
// DIBUJAR PISO (PLANO EN z = zPiso)
// =====================================================

void dibujarPiso(
    sf::RenderWindow& ventana,
    double zPiso,
    double mitad,
    double camX, double camY, double camZ,
    double yaw, double pitch,
    double escalaZoom
) {
    // Relleno del plano
    const double esq[4][2] = {
        {-mitad, -mitad},
        { mitad, -mitad},
        { mitad,  mitad},
        {-mitad,  mitad}
    };

    sf::VertexArray suelo(sf::PrimitiveType::TriangleFan);

    for (int k = 0; k < 4; k++) {
        suelo.append(sf::Vertex(
            proyectarPunto(
                esq[k][0], esq[k][1], zPiso,
                camX, camY, camZ, yaw, pitch, escalaZoom
            ),
            sf::Color(70, 90, 110, 170)
        ));
    }

    ventana.draw(suelo);

    // Cuadricula
    const int divisiones = 20;

    sf::VertexArray lineas(sf::PrimitiveType::Lines);
    const sf::Color colorLinea(150, 170, 190, 200);

    for (int i = 0; i <= divisiones; i++) {

        double t = -mitad + 2.0 * mitad * i / divisiones;

        lineas.append(sf::Vertex(
            proyectarPunto(t, -mitad, zPiso, camX, camY, camZ, yaw, pitch, escalaZoom),
            colorLinea
        ));
        lineas.append(sf::Vertex(
            proyectarPunto(t, mitad, zPiso, camX, camY, camZ, yaw, pitch, escalaZoom),
            colorLinea
        ));

        lineas.append(sf::Vertex(
            proyectarPunto(-mitad, t, zPiso, camX, camY, camZ, yaw, pitch, escalaZoom),
            colorLinea
        ));
        lineas.append(sf::Vertex(
            proyectarPunto(mitad, t, zPiso, camX, camY, camZ, yaw, pitch, escalaZoom),
            colorLinea
        ));
    }

    ventana.draw(lineas);
}

// =====================================================
// DIBUJAR PARED (PLANO n.r = d)
// =====================================================

void dibujarPared(
    sf::RenderWindow& ventana,
    double nx, double ny, double nz, double d,
    double zRef, double mitad,
    double camX, double camY, double camZ,
    double yaw, double pitch,
    double escalaZoom
) {
    // Centro: el punto (0, 0, zRef) proyectado sobre el plano
    double s = nz * zRef - d;

    double cx = -s * nx;
    double cy = -s * ny;
    double cz = zRef - s * nz;

    // Dos vectores tangentes al plano
    double ax = 0.0, ay = 0.0, az = 1.0;

    if (std::abs(nz) > 0.9) {
        ax = 1.0;
        az = 0.0;
    }

    double t1x = ny * az - nz * ay;
    double t1y = nz * ax - nx * az;
    double t1z = nx * ay - ny * ax;

    double l1 = std::sqrt(t1x*t1x + t1y*t1y + t1z*t1z);
    t1x /= l1;
    t1y /= l1;
    t1z /= l1;

    double t2x = ny * t1z - nz * t1y;
    double t2y = nz * t1x - nx * t1z;
    double t2z = nx * t1y - ny * t1x;

    const double h1 = mitad;
    const double h2 = mitad * 0.5;

    const double signos[4][2] = {
        { 1.0,  1.0},
        {-1.0,  1.0},
        {-1.0, -1.0},
        { 1.0, -1.0}
    };

    sf::VertexArray relleno(sf::PrimitiveType::TriangleFan);
    sf::VertexArray borde(sf::PrimitiveType::LineStrip);

    for (int k = 0; k <= 4; k++) {

        const double* sg = signos[k % 4];

        sf::Vector2f p = proyectarPunto(
            cx + sg[0] * h1 * t1x + sg[1] * h2 * t2x,
            cy + sg[0] * h1 * t1y + sg[1] * h2 * t2y,
            cz + sg[0] * h1 * t1z + sg[1] * h2 * t2z,
            camX, camY, camZ, yaw, pitch, escalaZoom
        );

        if (k < 4) {
            relleno.append(sf::Vertex(p, sf::Color(140, 100, 70, 90)));
        }

        borde.append(sf::Vertex(p, sf::Color(200, 160, 120, 220)));
    }

    ventana.draw(relleno);
    ventana.draw(borde);
}

// =====================================================
// ENERGIA DEL SISTEMA
// =====================================================

struct Energia {

    double cinetica = 0.0;
    double potencial = 0.0;
    double mecanica = 0.0;

};

// =====================================================
// CALCULAR ENERGIAS DE TODA LA TRAYECTORIA
// =====================================================

std::vector<Energia> calcularEnergias(
    const std::vector<PuntoEDO>& trayectoria,
    const Sistema& sistema
) {

    std::size_t N = sistema.getCantidad();

    // Obtener todos los resortes del sistema.

    std::vector<DatosResorte> resortes;

    for (const auto& interaccion : sistema.getInteracciones()) {

        DatosResorte datos{};

        if (interaccion->obtenerDatosResorte(datos)) {
            resortes.push_back(datos);
        }
    }

    std::vector<Energia> energias(trayectoria.size());

    // Calcular energia en cada instante.

    for (std::size_t f = 0; f < trayectoria.size(); f++) {

        const auto& Y = trayectoria[f].y;

        if (Y.size() < 6 * N)
            continue;

        Energia energia;

        // -----------------------------------------
        // ENERGIA CINETICA
        // -----------------------------------------

        for (std::size_t i = 0; i < N; i++) {

            double vx = Y[6 * i + 3];
            double vy = Y[6 * i + 4];
            double vz = Y[6 * i + 5];

            double masa = sistema.getParticula(i).getMasa();

            energia.cinetica += 0.5 * masa *
                (vx * vx + vy * vy + vz * vz);
        }

        // -----------------------------------------
        // ENERGIA POTENCIAL ELASTICA
        // -----------------------------------------

        for (const auto& resorte : resortes) {

            if (resorte.indiceA >= N)
                continue;

            Vector3D A(
                Y[6 * resorte.indiceA],
                Y[6 * resorte.indiceA + 1],
                Y[6 * resorte.indiceA + 2]
            );

            Vector3D B;

            if (resorte.tieneAncla) {

                B = resorte.ancla;

            } else {

                if (resorte.indiceB >= N)
                    continue;

                B = Vector3D(
                    Y[6 * resorte.indiceB],
                    Y[6 * resorte.indiceB + 1],
                    Y[6 * resorte.indiceB + 2]
                );
            }

            double dx = A.getX() - B.getX();
            double dy = A.getY() - B.getY();
            double dz = A.getZ() - B.getZ();

            double longitud = std::sqrt(
                dx * dx + dy * dy + dz * dz
            );

            double deformacion =
                longitud - resorte.longitudNatural;

            energia.potencial +=
                0.5 * resorte.k *
                deformacion * deformacion;
        }

        energia.mecanica =
            energia.cinetica + energia.potencial;

        energias[f] = energia;
    }

    return energias;
}

// =====================================================
// DIBUJAR GRAFICA DE ENERGIA
// =====================================================


void dibujarGraficaEnergia(
    sf::RenderWindow& ventana,
    sf::Font& fuente,
    const std::vector<Energia>& energias,
    std::size_t frame
) {

    if (energias.empty())
        return;

    frame = std::min(frame, energias.size() - 1);

    // -----------------------------------------
    // DIMENSIONES DEL PANEL
    // -----------------------------------------

    float ancho = 650.0f;
    float alto = 400.0f;

    float x = ANCHO - ancho - 20.0f;
    float y = ALTO - alto - 45.0f;

    sf::RectangleShape panel({ancho, alto});

    panel.setPosition({x, y});
    panel.setFillColor(sf::Color(5, 10, 20, 225));
    panel.setOutlineThickness(1.0f);
    panel.setOutlineColor(sf::Color(100, 120, 150));

    ventana.draw(panel);

    // -----------------------------------------
    // TITULO
    // -----------------------------------------

    dibujarTexto(
        ventana,
        fuente,
        "ENERGIA DEL SISTEMA",
        20,
        {x + 20.0f, y + 12.0f},
        sf::Color(100, 210, 255)
    );

    // -----------------------------------------
    // ENERGIA MAXIMA PARA LA ESCALA
    // -----------------------------------------

    double maxEnergia = 0.0;

    for (const auto& e : energias) {

        maxEnergia = std::max(maxEnergia, e.cinetica);
        maxEnergia = std::max(maxEnergia, e.potencial);
    }

    if (maxEnergia < 1e-12)
        maxEnergia = 1.0;

    maxEnergia *= 1.10;

    // -----------------------------------------
    // AREA DE GRAFICACION
    // -----------------------------------------

    float gx = x + 65.0f;
    float gy = y + 65.0f;

    float gw = ancho - 90.0f;
    float gh = 245.0f;

    // -----------------------------------------
    // EJES
    // -----------------------------------------

    sf::VertexArray ejes(sf::PrimitiveType::Lines);

    ejes.append(sf::Vertex(
        {gx, gy},
        sf::Color(180, 180, 180)
    ));

    ejes.append(sf::Vertex(
        {gx, gy + gh},
        sf::Color(180, 180, 180)
    ));

    ejes.append(sf::Vertex(
        {gx, gy + gh},
        sf::Color(180, 180, 180)
    ));

    ejes.append(sf::Vertex(
        {gx + gw, gy + gh},
        sf::Color(180, 180, 180)
    ));

    ventana.draw(ejes);

    // -----------------------------------------
    // CUADRICULA
    // -----------------------------------------

    for (int i = 1; i <= 4; i++) {

        float py = gy + gh * i / 5.0f;

        sf::VertexArray linea(sf::PrimitiveType::Lines);

        linea.append(sf::Vertex(
            {gx, py},
            sf::Color(70, 80, 100)
        ));

        linea.append(sf::Vertex(
            {gx + gw, py},
            sf::Color(70, 80, 100)
        ));

        ventana.draw(linea);
    }

    // -----------------------------------------
    // DIBUJAR UNA CURVA
    // -----------------------------------------

    auto dibujarCurva = [&](int tipo, sf::Color color) {

        sf::VertexArray curva(sf::PrimitiveType::LineStrip);

        for (std::size_t i = 0; i <= frame; i++) {

            double valor = 0.0;

            if (tipo == 0)
                valor = energias[i].cinetica;

            else
                valor = energias[i].potencial;

            float px = gx;

            if (energias.size() > 1) {

                px += gw *
                    static_cast<float>(i) /
                    static_cast<float>(energias.size() - 1);
            }

            float py = gy + gh -
                gh * static_cast<float>(valor / maxEnergia);

            curva.append(sf::Vertex(
                {px, py},
                color
            ));
        }

        ventana.draw(curva);
    };

    // -----------------------------------------
    // CURVAS SUPERPUESTAS
    // -----------------------------------------

    // Energia cinetica
    dibujarCurva(
        0,
        sf::Color(80, 180, 255)
    );

    // Energia potencial elastica
    dibujarCurva(
        1,
        sf::Color(255, 170, 70)
    );

    // -----------------------------------------
    // LEYENDA
    // -----------------------------------------

    dibujarTexto(
        ventana,
        fuente,
        "Ec - Energia cinetica",
        14,
        {x + 20.0f, y + 325.0f},
        sf::Color(80, 180, 255)
    );

    dibujarTexto(
        ventana,
        fuente,
        "Ep - Energia potencial elastica",
        14,
        {x + 250.0f, y + 325.0f},
        sf::Color(255, 170, 70)
    );

    // -----------------------------------------
    // ERROR RELATIVO DE ENERGIA MECANICA
    // -----------------------------------------

    double E0 = energias[0].mecanica;
    double Eactual = energias[frame].mecanica;

    char buffer[128];

    if (std::abs(E0) > 1e-12) {

        double error =
            std::abs(Eactual - E0) /
            std::abs(E0) * 100.0;

        std::snprintf(
            buffer,
            sizeof(buffer),
            "Error relativo de Em: %.6f %%",
            error
        );

    } else {

        std::snprintf(
            buffer,
            sizeof(buffer),
            "Error relativo de Em: no definido"
        );
    }

    dibujarTexto(
        ventana,
        fuente,
        buffer,
        13,
        {x + 20.0f, y + 350.0f},
        sf::Color(230, 230, 230)
    );

    // -----------------------------------------
    // VALORES ACTUALES
    // -----------------------------------------

    std::snprintf(
        buffer,
        sizeof(buffer),
        "Ec: %.4e J    Ep: %.4e J",
        energias[frame].cinetica,
        energias[frame].potencial
    );

    dibujarTexto(
        ventana,
        fuente,
        buffer,
        13,
        {x + 20.0f, y + 372.0f},
        sf::Color(220, 220, 220)
    );
}


// =====================================================
// ANIMACION PRINCIPAL
// =====================================================

void animarSFML(
    const std::vector<PuntoEDO>& trayectoria,
    const Sistema& sistema,
    const ConfigAnimacion& config
) {

    if (trayectoria.empty())
        return;

    std::size_t N = sistema.getCantidad();

    if (N == 0)
        return;

    // -------------------------------------------------
    // OBTENER LOS RESORTES DEL SISTEMA
    // -------------------------------------------------

    std::vector<DatosResorte> resortes;

    for (const auto& interaccion : sistema.getInteracciones()) {

        DatosResorte datos{};

        if (interaccion->obtenerDatosResorte(datos)) {
            resortes.push_back(datos);
        }
    }

    bool hayResortes = !resortes.empty();

    // Calcular las energias solamente si existen resortes.

    std::vector<Energia> energias;

    if (hayResortes) {
        energias = calcularEnergias(trayectoria, sistema);
    }

    bool mostrarGraficaEnergia = hayResortes;

    // -------------------------------------------------
    // VENTANA
    // -------------------------------------------------

    sf::RenderWindow ventana(
        sf::VideoMode({ANCHO, ALTO}),
        config.titulo
    );

    ventana.setFramerateLimit(60);

    // -------------------------------------------------
    // FUENTE
    // -------------------------------------------------

    sf::Font fuente;

    if (!fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        return;
    }

    // -------------------------------------------------
    // ESTRELLAS
    // -------------------------------------------------

    std::vector<Estrella> estrellas = generarEstrellas();

    // -------------------------------------------------
    // COLORES Y RADIOS
    // -------------------------------------------------

    std::vector<sf::Color> colores = config.colores;

    if (colores.empty()) {

        colores = {
            sf::Color(255, 90, 90),
            sf::Color(90, 170, 255),
            sf::Color(100, 255, 150),
            sf::Color(255, 220, 90)
        };
    }

    std::vector<float> radios = config.radios;

    if (radios.empty()) {
        radios = {11.0f, 8.0f, 6.0f};
    }

    // -------------------------------------------------
    // NOMBRES
    // -------------------------------------------------

    std::vector<std::string> nombres = config.nombres;

    if (nombres.empty() &&
        config.tipo == TipoSimulacion::GRAVEDAD_NEWTON &&
        N == 3) {

        nombres = {"Sol", "Tierra", "Luna"};
    }

    // -------------------------------------------------
    // CENTRO DE CAMARA Y ESCALA
    // -------------------------------------------------

    double camX = 0.0;
    double camY = 0.0;
    double camZ = 0.0;
    double camYaw = config.yawInicial;
    double camPitch = config.pitchInicial;

    const auto& y0 = trayectoria[0].y;

    // Cada particula debe aportar x, y, z, vx, vy, vz.
    if (y0.size() < 6 * N) {
        std::cerr << "ERROR: La trayectoria no contiene los datos esperados.\n";
        std::cerr << "Elementos recibidos: " << y0.size()
                  << " | Elementos esperados: " << 6 * N << '\n';
        return;
    }

    // Para gravedad, centrar inicialmente la camara en la primera
    // particula (el Sol en el ejemplo Sol-Tierra-Luna).
    if (config.tipo == TipoSimulacion::GRAVEDAD_NEWTON) {
        camX = y0[0];
        camY = y0[1];
        camZ = y0[2];
    } else {
        double sx = 0.0;
        double sy = 0.0;
        double sz = 0.0;

        for (std::size_t i = 0; i < N; i++) {
            sx += y0[6 * i];
            sy += y0[6 * i + 1];
            sz += y0[6 * i + 2];
        }

        camX = sx / static_cast<double>(N);
        camY = sy / static_cast<double>(N);
        camZ = sz / static_cast<double>(N);
    }

    // -------------------------------------------------
    // ESCALA AUTOMATICA
    // -------------------------------------------------

    double maxDist = 1.0;

    for (std::size_t i = 0; i < N; i++) {
        const double dx = y0[6 * i] - camX;
        const double dy = y0[6 * i + 1] - camY;
        const double dz = y0[6 * i + 2] - camZ;
        const double distancia = std::sqrt(dx * dx + dy * dy + dz * dz);
        maxDist = std::max(maxDist, distancia);
    }

    const double margen = 0.42;

    const double escalaAuto = std::min(
        static_cast<double>(ANCHO) * margen / maxDist,
        static_cast<double>(ALTO) * margen / maxDist
    );

    // En gravedad SI (metros), la escala se calcula automaticamente.
    // Para las demas simulaciones se conserva el comportamiento anterior.
    double escala = (config.tipo == TipoSimulacion::GRAVEDAD_NEWTON)
        ? escalaAuto
        : ((config.escala > 0.0f) ? config.escala : escalaAuto);

    double zoom = 1.0;

    // -------------------------------------------------
    // ESTELAS
    // -------------------------------------------------

    std::vector<std::vector<PuntoEstela>> estelas(N);

    bool mostrarEstelas = config.mostrarEstelas;
    bool mostrarPanel = config.mostrarPanel;

    // -------------------------------------------------
    // REPRODUCCION
    // -------------------------------------------------

    std::size_t frame = 0;
    std::size_t pasosPorFrame = config.pasosPorFrame;

    if (pasosPorFrame == 0)
        pasosPorFrame = 1;

    bool pausado = false;

    bool arrastrando = false;     // click izq: orbitar
    bool panArrastrando = false;  // click der: desplazar
    sf::Vector2f mouseAnterior{};

    std::size_t ultimoFrameEstela =
        static_cast<std::size_t>(-1);

    // -------------------------------------------------
    // BUCLE PRINCIPAL
    // -------------------------------------------------

    while (ventana.isOpen()) {

        // =============================================
        // EVENTOS
        // =============================================

        while (const std::optional evento = ventana.pollEvent()) {

            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }

            // -----------------------------------------
            // RESIZE
            // -----------------------------------------

            if (const auto* resized =
                evento->getIf<sf::Event::Resized>()) {

                ANCHO = resized->size.x;
                ALTO = resized->size.y;

                sf::View view(sf::FloatRect(
                    {0.0f, 0.0f},
                    {(float)ANCHO, (float)ALTO}
                ));

                ventana.setView(view);

                estrellas = generarEstrellas();
            }

            // -----------------------------------------
            // TECLADO
            // -----------------------------------------

            if (const auto* tecla =
                evento->getIf<sf::Event::KeyPressed>()) {

                switch (tecla->code) {

                    case sf::Keyboard::Key::Space:
                        pausado = !pausado;
                        break;

                    case sf::Keyboard::Key::R:

                        frame = 0;

                        ultimoFrameEstela =
                            static_cast<std::size_t>(-1);

                        for (auto& e : estelas)
                            e.clear();

                        break;

                    case sf::Keyboard::Key::T:
                        mostrarEstelas = !mostrarEstelas;
                        break;

                    case sf::Keyboard::Key::I:
                        mostrarPanel = !mostrarPanel;
                        break;

                    case sf::Keyboard::Key::V:
                        camYaw = config.yawInicial;
                        camPitch = config.pitchInicial;
                        break;

                    case sf::Keyboard::Key::E:

                        if (hayResortes) {
                            mostrarGraficaEnergia =
                                !mostrarGraficaEnergia;
                        }

                        break;

                    case sf::Keyboard::Key::C: {

                        // Recentrar camara en el frame actual.

                        const auto& yf = trayectoria[frame].y;

                        if (config.tipo ==
                                TipoSimulacion::GRAVEDAD_NEWTON &&
                            yf.size() >= 3) {

                            camX = yf[0];
                            camY = yf[1];
                            camZ = yf[2];

                        } else {

                            double sx = 0.0;
                            double sy = 0.0;
                            double sz = 0.0;

                            int c = 0;

                            for (std::size_t i = 0; i < N; i++) {

                                if (6 * i + 2 >= yf.size())
                                    break;

                                sx += yf[6 * i];
                                sy += yf[6 * i + 1];
                                sz += yf[6 * i + 2];

                                c++;
                            }

                            if (c > 0) {

                                camX = sx / c;
                                camY = sy / c;
                                camZ = sz / c;
                            }
                        }

                        break;
                    }

                    case sf::Keyboard::Key::Up:

                        pasosPorFrame = std::min<std::size_t>(
                            pasosPorFrame + 1,
                            200
                        );

                        break;

                    case sf::Keyboard::Key::Down:

                        pasosPorFrame = std::max<std::size_t>(
                            pasosPorFrame - 1,
                            1
                        );

                        break;

                    default:
                        break;
                }
            }

            // -----------------------------------------
            // ZOOM CON RUEDA
            // -----------------------------------------

            if (const auto* rueda =
                evento->getIf<sf::Event::MouseWheelScrolled>()) {

                if (rueda->delta > 0)
                    zoom *= 1.1f;

                else
                    zoom /= 1.1f;

                zoom = std::clamp(zoom, 0.02, 200.0);
            }

            // -----------------------------------------
            // CLICK IZQ: ORBITAR | CLICK DER: DESPLAZAR
            // -----------------------------------------

            if (const auto* presionado =
                evento->getIf<sf::Event::MouseButtonPressed>()) {

                if (presionado->button == sf::Mouse::Button::Left) {

                    arrastrando = true;

                    mouseAnterior =
                        ventana.mapPixelToCoords(presionado->position);

                } else if (presionado->button == sf::Mouse::Button::Right) {

                    panArrastrando = true;

                    mouseAnterior =
                        ventana.mapPixelToCoords(presionado->position);
                }
            }

            if (const auto* soltado =
                evento->getIf<sf::Event::MouseButtonReleased>()) {

                if (soltado->button == sf::Mouse::Button::Left) {
                    arrastrando = false;
                }

                if (soltado->button == sf::Mouse::Button::Right) {
                    panArrastrando = false;
                }
            }

            if (const auto* movimiento =
                evento->getIf<sf::Event::MouseMoved>()) {

                if (arrastrando || panArrastrando) {

                    sf::Vector2f actual =
                        ventana.mapPixelToCoords(movimiento->position);

                    sf::Vector2f delta = actual - mouseAnterior;

                    if (arrastrando) {

                        const double sensibilidad = 0.006;
                        const double limitePitch = 1.55; // ~89 grados

                        camYaw -= delta.x * sensibilidad;
                        camPitch += delta.y * sensibilidad;

                        camPitch = std::clamp(
                            camPitch, -limitePitch, limitePitch
                        );
                    }

                    if (panArrastrando) {

                        const double cy = std::cos(camYaw);
                        const double sy = std::sin(camYaw);
                        const double cp = std::cos(camPitch);
                        const double sp = std::sin(camPitch);

                        const double derechaX = cy;
                        const double derechaY = sy;

                        const double arribaX = -sy * cp;
                        const double arribaY =  cy * cp;
                        const double arribaZ =  sp;

                        const double factor = 1.0 / (escala * zoom);

                        camX += (-delta.x * derechaX + delta.y * arribaX) * factor;
                        camY += (-delta.x * derechaY + delta.y * arribaY) * factor;
                        camZ += (delta.y * arribaZ) * factor;
                    }

                    mouseAnterior = actual;
                }
            }
        }

        if (!ventana.isOpen())
            break;

        // =============================================
        // AVANZAR SIMULACION
        // =============================================

        if (!pausado) {

            for (std::size_t i = 0; i < pasosPorFrame; i++) {

                if (frame + 1 < trayectoria.size())
                    frame++;

                else
                    break;
            }
        }

        // =============================================
        // POSICIONES EN PANTALLA
        // =============================================

        const auto& Y = trayectoria[frame].y;

        std::vector<sf::Vector2f> posiciones(N);

        for (std::size_t i = 0; i < N; i++) {

            if (6 * i + 2 >= Y.size()) {
                posiciones[i] = {
                    ANCHO / 2.0f,
                    ALTO / 2.0f
                };
                continue;
            }

            posiciones[i] = proyectarPunto(
                Y[6 * i], Y[6 * i + 1], Y[6 * i + 2],
                camX, camY, camZ,
                camYaw, camPitch,
                escala * zoom
            );
        }

        // =============================================
        // GUARDAR ESTELAS
        // =============================================

        if (mostrarEstelas && frame != ultimoFrameEstela) {

            for (std::size_t i = 0; i < N; i++) {

                if (6 * i + 2 >= Y.size())
                    continue;

                double x = Y[6 * i];
                double y = Y[6 * i + 1];
                double z = Y[6 * i + 2];

                estelas[i].push_back({x, y, z});

                if (estelas[i].size() > 1500)
                    estelas[i].erase(estelas[i].begin());
            }

            ultimoFrameEstela = frame;
        }

        // =============================================
        // DIBUJAR FONDO
        // =============================================

        dibujarEscenario(ventana, config.tipo, estrellas);

        // =============================================
        // DIBUJAR PISO
        // =============================================

        if (config.mostrarPiso) {
            dibujarPiso(
                ventana,
                config.zPiso,
                config.tamanoPiso,
                camX, camY, camZ,
                camYaw, camPitch,
                escala * zoom
            );
        }

        // =============================================
        // DIBUJAR PAREDES
        // =============================================

        for (const auto& p : sistema.getParedes()) {
            dibujarPared(
                ventana,
                p[0], p[1], p[2], p[3],
                config.zPiso + 0.5 * config.tamanoPiso,
                config.tamanoPiso,
                camX, camY, camZ,
                camYaw, camPitch,
                escala * zoom
            );
        }

        // =============================================
        // DIBUJAR TODOS LOS RESORTES
        // =============================================

        for (const auto& resorte : resortes) {

            if (resorte.indiceA >= N)
                continue;

            sf::Vector2f A = posiciones[resorte.indiceA];

            sf::Vector2f B;

            if (resorte.tieneAncla) {

                // Transformar la posicion fija del ancla
                // desde coordenadas del mundo a pantalla.

                B = proyectarPunto(
                    resorte.ancla.getX(),
                    resorte.ancla.getY(),
                    resorte.ancla.getZ(),
                    camX, camY, camZ,
                    camYaw, camPitch,
                    escala * zoom
                );

                dibujarResorte(ventana, A, B);

                dibujarAncla(ventana, B);

            } else {

                // Resorte entre dos particulas.

                if (resorte.indiceB >= N)
                    continue;

                B = posiciones[resorte.indiceB];

                dibujarResorte(ventana, A, B);
            }
        }

        // =============================================
        // DIBUJAR ESTELAS
        // =============================================

        if (mostrarEstelas) {

            for (std::size_t i = 0; i < N; i++) {

                if (estelas[i].size() < 2)
                    continue;

                sf::Color c = colores[i % colores.size()];

                sf::VertexArray linea(sf::PrimitiveType::LineStrip);

                std::size_t total = estelas[i].size();

                for (std::size_t k = 0; k < total; k++) {

                    sf::Vector2f p = proyectarPunto(
                        estelas[i][k].x,
                        estelas[i][k].y,
                        estelas[i][k].z,
                        camX, camY, camZ,
                        camYaw, camPitch,
                        escala * zoom
                    );

                    float alpha = 30.0f +
                        200.0f * (
                            static_cast<float>(k) /
                            static_cast<float>(total)
                        );

                    linea.append(sf::Vertex(
                        p,
                        sf::Color(
                            c.r,
                            c.g,
                            c.b,
                            static_cast<std::uint8_t>(alpha)
                        )
                    ));
                }

                ventana.draw(linea);
            }
        }

        // =============================================
        // DIBUJAR PARTICULAS
        // =============================================

        for (std::size_t i = 0; i < N; i++) {

            float radio = radios[i % radios.size()];
            sf::Color color = colores[i % colores.size()];

            // -----------------------------------------
            // AGUJERO NEGRO
            // -----------------------------------------

            bool esAgujeroNegro =
                (color.r < 60 && color.g < 60 && color.b < 60);

            if (esAgujeroNegro) {

                // Glow exterior naranja.

                for (int k = 6; k >= 1; --k) {

                    float r = radio * (1.0f + k * 0.9f);

                    sf::CircleShape glow(r, 64);

                    glow.setOrigin({r, r});
                    glow.setPosition(posiciones[i]);

                    glow.setFillColor(sf::Color(
                        255,
                        120,
                        40,
                        static_cast<std::uint8_t>(8 * (7 - k))
                    ));

                    ventana.draw(glow);
                }

                // Disco de acrecion externo.

                float rAro2 = radio * 3.6f;

                sf::CircleShape aro2(rAro2, 64);

                aro2.setOrigin({rAro2, rAro2});
                aro2.setPosition(posiciones[i]);
                aro2.setScale({1.0f, 0.35f});
                aro2.setFillColor(sf::Color::Transparent);
                aro2.setOutlineThickness(radio * 0.5f);
                aro2.setOutlineColor(sf::Color(255, 200, 100, 90));

                ventana.draw(aro2);

                // Disco de acrecion interno.

                float rAro = radio * 2.4f;

                sf::CircleShape aro(rAro, 64);

                aro.setOrigin({rAro, rAro});
                aro.setPosition(posiciones[i]);
                aro.setScale({1.0f, 0.35f});
                aro.setFillColor(sf::Color::Transparent);
                aro.setOutlineThickness(radio * 0.9f);
                aro.setOutlineColor(sf::Color(255, 150, 50, 220));

                ventana.draw(aro);

                // Anillo de fotones.

                float rFoton = radio * 1.15f;

                sf::CircleShape foton(rFoton, 64);

                foton.setOrigin({rFoton, rFoton});
                foton.setPosition(posiciones[i]);
                foton.setFillColor(sf::Color::Transparent);
                foton.setOutlineThickness(1.5f);
                foton.setOutlineColor(sf::Color(255, 240, 200));

                ventana.draw(foton);

                // Horizonte de sucesos.

                sf::CircleShape nucleo(radio);

                nucleo.setOrigin({radio, radio});
                nucleo.setPosition(posiciones[i]);
                nucleo.setFillColor(sf::Color::Black);

                ventana.draw(nucleo);

                if (i < nombres.size()) {

                    dibujarEtiqueta(
                        ventana,
                        fuente,
                        nombres[i],
                        posiciones[i],
                        sf::Color(255, 180, 80)
                    );
                }

                continue;
            }

            // -----------------------------------------
            // SOL
            // -----------------------------------------

            bool esSol =
                (config.tipo == TipoSimulacion::GRAVEDAD_NEWTON)
                && (i == 0);

            if (esSol) {

                for (int k = 4; k >= 1; --k) {

                    sf::CircleShape glow(
                        radio * (1.0f + k * 0.6f)
                    );

                    glow.setOrigin({
                        glow.getRadius(),
                        glow.getRadius()
                    });

                    glow.setPosition(posiciones[i]);

                    glow.setFillColor(sf::Color(
                        color.r,
                        color.g,
                        color.b,
                        static_cast<std::uint8_t>(15 * k)
                    ));

                    ventana.draw(glow);
                }

            } else {

                sf::CircleShape halo(radio * 1.8f);

                halo.setOrigin({
                    radio * 1.8f,
                    radio * 1.8f
                });

                halo.setPosition(posiciones[i]);

                halo.setFillColor(
                    sf::Color(color.r, color.g, color.b, 35)
                );

                ventana.draw(halo);
            }

            sf::CircleShape particula(radio);

            particula.setOrigin({radio, radio});
            particula.setPosition(posiciones[i]);
            particula.setFillColor(color);
            particula.setOutlineThickness(1.5f);
            particula.setOutlineColor(sf::Color::White);

            ventana.draw(particula);

            if (i < nombres.size()) {

                dibujarEtiqueta(
                    ventana,
                    fuente,
                    nombres[i],
                    posiciones[i],
                    sf::Color(240, 240, 240)
                );
            }
        }

        // =============================================
        // PANEL DE INFORMACION
        // =============================================

        if (mostrarPanel) {

            sf::RectangleShape panel({320.0f, 205.0f});

            panel.setPosition({20.0f, 20.0f});
            panel.setFillColor(sf::Color(0, 0, 0, 175));
            panel.setOutlineThickness(1.0f);
            panel.setOutlineColor(sf::Color(120, 120, 140));

            ventana.draw(panel);

            dibujarTexto(
                ventana,
                fuente,
                config.titulo,
                20,
                {35.0f, 30.0f},
                sf::Color(100, 210, 255)
            );

            dibujarTexto(
                ventana,
                fuente,
                "Particulas: " + std::to_string(N),
                15,
                {35.0f, 65.0f}
            );

            char buf[96];

            std::snprintf(
                buf,
                sizeof(buf),
                "Tiempo: %.3f s",
                trayectoria[frame].t
            );

            dibujarTexto(
                ventana,
                fuente,
                buf,
                15,
                {35.0f, 90.0f}
            );

            std::snprintf(
                buf,
                sizeof(buf),
                "Frame: %zu / %zu",
                frame,
                trayectoria.size() - 1
            );

            dibujarTexto(
                ventana,
                fuente,
                buf,
                15,
                {35.0f, 115.0f}
            );

            std::snprintf(
                buf,
                sizeof(buf),
                "Escala: %.3e px/m",
                escala * zoom
            );

            dibujarTexto(
                ventana,
                fuente,
                buf,
                13,
                {35.0f, 140.0f},
                sf::Color(180, 200, 220)
            );

            dibujarTexto(
                ventana,
                fuente,
                pausado ? "PAUSADO" : "REPRODUCIENDO",
                15,
                {35.0f, 168.0f},
                pausado
                    ? sf::Color(255, 180, 80)
                    : sf::Color(100, 255, 130)
            );
        }

        // =============================================
        // GRAFICA DE ENERGIA
        // =============================================

        if (mostrarGraficaEnergia && hayResortes) {

            dibujarGraficaEnergia(
                ventana,
                fuente,
                energias,
                frame
            );
        }

        // =============================================
        // CONTROLES INFERIORES
        // =============================================

        dibujarTexto(
            ventana,
            fuente,
            "SPACE: Pausa | R: Reiniciar | C: Recentrar | V: Vista inicial | T: Estelas | I: Panel | E: Energia | UP/DOWN: Velocidad | Rueda: Zoom | Click izq+Arrastrar: Rotar | Click der+Arrastrar: Mover",
            13,
            {20.0f, ALTO - 30.0f},
            sf::Color(220, 220, 220)
        );

        // =============================================
        // MOSTRAR
        // =============================================

        ventana.display();
    }
}