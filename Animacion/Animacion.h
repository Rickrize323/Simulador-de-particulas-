#ifndef ANIMACION_H
#define ANIMACION_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <cstddef>
#include <string>

#include "../EDO/EDO.h"

class Sistema;

// =====================================================
// TIPO DE SIMULACION
// =====================================================

enum class TipoSimulacion {

    GRAVEDAD_NEWTON,
    CAIDA_LIBRE,
    TIRO_PARABOLICO,
    AMORTIGUAMIENTO,
    RESORTES,
    COLISIONES,
    GENERICA
};

// =====================================================
// CONFIGURACION DE ANIMACION
// =====================================================

struct ConfigAnimacion {

    TipoSimulacion tipo = TipoSimulacion::GENERICA;

    std::string titulo = "Simulador fisico";

    float escala = 100.0f;

    std::vector<float> radios;
    std::vector<sf::Color> colores;
    std::vector<std::string> nombres;

    bool mostrarEstelas = true;
    bool mostrarPanel = true;

    bool mostrarGraficaEnergia = true;

    std::size_t pasosPorFrame = 4;

};

// =====================================================
// FUNCION PRINCIPAL
// =====================================================

void animarSFML(
    const std::vector<PuntoEDO>& trayectoria,
    const Sistema& sistema,
    const ConfigAnimacion& config
);

#endif