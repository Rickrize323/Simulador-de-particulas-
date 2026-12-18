#pragma once

#include <vector>
#include <string>
#include <utility>
#include <cstddef>

// =====================================================
// CONSTANTES
// =====================================================

constexpr double PI = 3.14159265358979323846;
constexpr int FRECUENCIA_MUESTREO = 44100;

constexpr int N_OSC = 1024;
constexpr int BLOQUE_FFT = 1024;
constexpr int HOP = BLOQUE_FFT / 2;
constexpr int TAM_ESPECTRO = BLOQUE_FFT / 2;

// =====================================================
// ESTRUCTURAS
// =====================================================

struct Onda {
    double w;
    double A;
};

// factor: 0 = eliminar, 0<factor<1 = atenuar,
//         factor=1 = neutro, factor>1 = amplificar
struct BandaAudio {
    double inicio;
    double fin;
    double factor;
};

enum class Modo {
    SINTETIZADOR,
    ARCHIVO,
    MICROFONO
};

// =====================================================
// INICIALIZACION Y CIERRE
// =====================================================

bool iniciarAudio();
void detenerAudio();

// =====================================================
// ARCHIVOS DE AUDIO
// =====================================================

std::string abrirDialogoArchivo();
bool cargarCancion(const std::string& ruta);

// =====================================================
// CONTROL DE REPRODUCCION
// =====================================================

void pausarReproduccion();
void reanudarReproduccion();
bool estaPausado();

void activarReverso();
void desactivarReverso();
bool estaEnReverso();

// Detiene la cancion y vuelve al modo sintetizador.
void detenerCancion();

// =====================================================
// MICROFONO EN VIVO
// =====================================================

// Devuelve false si no hay dispositivo de entrada disponible
// (o si el device se inicializo solo en modo playback).
bool activarMicrofono();
void desactivarMicrofono();
bool estaMicrofonoActivo();

// =====================================================
// SINTETIZADOR
// =====================================================

void agregarOnda(double frecuencia, double amplitud);
void limpiarOndas();
void eliminarOnda(std::size_t indice);
std::vector<std::pair<double, double>> obtenerOndas();

// =====================================================
// INFORMACION PARA LA INTERFAZ
// =====================================================

std::vector<float> obtenerOnda();
std::vector<float> obtenerEspectro();
Modo obtenerModo();

// =====================================================
// VELOCIDAD
// =====================================================

void establecerVelocidad(double velocidad);
double obtenerVelocidad();

// =====================================================
// FILTROS / GANANCIAS
// =====================================================

void agregarFiltro(double frecuenciaInicio, double frecuenciaFin);
void agregarGanancia(double frecuenciaInicio, double frecuenciaFin, double factor);
void limpiarFiltros();
void eliminarFiltro(std::size_t indice);
std::vector<BandaAudio> obtenerBandas();