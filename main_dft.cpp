
#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <thread>
#include <chrono>
#include <algorithm>

#include "Metodos_numericos/graficadora.h"

#define DR_MP3_IMPLEMENTATION
#include "Metodos_numericos/dr_mp3.h"

using namespace std;

// =====================================================
// CONFIGURACION
// =====================================================

const int N = 2048;
const int HOP = 1024;
const double SEGUNDOS = 45.0;
const double PI = 3.14159265358979323846;

// =====================================================
// DFT PARALELIZADA
// =====================================================

void dftParalela(
    const vector<double>& x,
    vector<double>& amplitud,
    const vector<double>& coseno,
    const vector<double>& seno)
{
    const int K = N / 2 + 1;

    unsigned int numeroHilos = thread::hardware_concurrency();

    if (numeroHilos == 0)
        numeroHilos = 4;

    numeroHilos = min(numeroHilos, (unsigned int)K);

    vector<thread> hilos;

    auto calcular = [&](int inicio, int fin)
    {
        for (int k = inicio; k < fin; k++)
        {
            double real = 0.0;
            double imaginaria = 0.0;

            int indice = 0;

            for (int j = 0; j < N; j++)
            {
                real += x[j] * coseno[indice];
                imaginaria -= x[j] * seno[indice];

                indice += k;

                if (indice >= N)
                    indice %= N;
            }

            amplitud[k] = sqrt(real * real + imaginaria * imaginaria);
        }
    };

    int frecuenciasPorHilo = K / numeroHilos;
    int sobrantes = K % numeroHilos;
    int inicio = 0;

    for (unsigned int i = 0; i < numeroHilos; i++)
    {
        int cantidad = frecuenciasPorHilo + (i < sobrantes ? 1 : 0);
        int fin = inicio + cantidad;

        hilos.emplace_back(calcular, inicio, fin);

        inicio = fin;
    }

    for (auto& hilo : hilos)
        hilo.join();
}

// =====================================================
// VENTANA DE HANN
// =====================================================

void construirVentana(
    const vector<double>& audio,
    vector<double>& ventana,
    const vector<double>& hann,
    int inicio)
{
    for (int i = 0; i < N; i++)
    {
        int indice = inicio + i;

        double muestra = 0.0;

        if (indice >= 0 && indice < (int)audio.size())
            muestra = audio[indice];

        ventana[i] = muestra * hann[i];
    }
}

// =====================================================
// MAIN
// =====================================================

int main()
{
    // -------------------------------------------------
    // CARGAR AUDIO
    // -------------------------------------------------

    const char* archivo = "audio.mp3";

    drmp3_config config;
    drmp3_uint64 totalFrames = 0;

    float* buffer = drmp3_open_file_and_read_pcm_frames_f32(
        archivo,
        &config,
        &totalFrames,
        nullptr
    );

    if (buffer == nullptr)
    {
        cerr << "No se pudo abrir el archivo de audio.\n";
        return 1;
    }

    int canales = config.channels;
    int frecuenciaMuestreo = config.sampleRate;

    drmp3_uint64 frames45 = min(
        totalFrames,
        (drmp3_uint64)(frecuenciaMuestreo * SEGUNDOS)
    );

    vector<double> audio;
    audio.reserve(frames45);

    // Convertir a mono
    for (drmp3_uint64 i = 0; i < frames45; i++)
    {
        double suma = 0.0;

        for (int c = 0; c < canales; c++)
            suma += buffer[i * canales + c];

        audio.push_back(suma / canales);
    }

    drmp3_free(buffer, nullptr);

    cout << "Audio cargado correctamente.\n";
    cout << "Frecuencia de muestreo: " << frecuenciaMuestreo << " Hz\n";
    cout << "Muestras procesadas: " << audio.size() << "\n";

    // -------------------------------------------------
    // PREPARAR VENTANA DE HANN
    // -------------------------------------------------

    vector<double> hann(N);
    vector<double> ventana(N, 0.0);

    for (int i = 0; i < N; i++)
    {
        hann[i] = 0.5 * (1.0 - cos(2.0 * PI * i / (N - 1)));
    }

    // -------------------------------------------------
    // TABLAS TRIGONOMETRICAS
    // -------------------------------------------------

    vector<double> coseno(N);
    vector<double> seno(N);

    for (int i = 0; i < N; i++)
    {
        double angulo = 2.0 * PI * i / N;

        coseno[i] = cos(angulo);
        seno[i] = sin(angulo);
    }

    // -------------------------------------------------
    // PREPARAR RESULTADOS
    // -------------------------------------------------

    const int K = N / 2 + 1;

    vector<double> espectroPromedio(K, 0.0);
    vector<double> amplitud(K, 0.0);

    int numeroVentanas = (audio.size() + HOP - 1) / HOP;

    // -------------------------------------------------
    // EJECUTAR DFT PARALELIZADA
    // -------------------------------------------------

    auto inicioTiempo = chrono::high_resolution_clock::now();

    for (int v = 0; v < numeroVentanas; v++)
    {
        construirVentana(audio, ventana, hann, v * HOP);

        dftParalela(ventana, amplitud, coseno, seno);

        for (int k = 0; k < K; k++)
            espectroPromedio[k] += amplitud[k];
    }

    auto finTiempo = chrono::high_resolution_clock::now();

    double tiempo = chrono::duration<double, milli>(
        finTiempo - inicioTiempo
    ).count();

    // -------------------------------------------------
    // PROMEDIAR ESPECTRO
    // -------------------------------------------------

    for (int k = 0; k < K; k++)
        espectroPromedio[k] /= numeroVentanas;

    // -------------------------------------------------
    // CONSTRUIR PUNTOS PARA GRAFICAR
    // -------------------------------------------------

    vector<Graficadora::Punto2D> puntos;

    for (int k = 0; k < K; k++)
    {
        double frecuencia = (double)k * frecuenciaMuestreo / N;

        double db = 20.0 * log10(espectroPromedio[k] + 1e-12);

        puntos.emplace_back(frecuencia, db);
    }

    // -------------------------------------------------
    // MOSTRAR RESULTADOS
    // -------------------------------------------------

    cout << "\n========== DFT PARALELIZADA ==========\n";
    cout << "Ventanas procesadas: " << numeroVentanas << "\n";
    cout << "Tamano de ventana: " << N << "\n";
    cout << "Salto entre ventanas: " << HOP << "\n";
    cout << "Tiempo total: " << tiempo << " ms\n";
    cout << "======================================\n";

    // -------------------------------------------------
    // GRAFICAR
    // -------------------------------------------------

    Graficadora grafica;

    grafica.setTitulo("Espectro promedio - DFT paralelizada");
    grafica.setXLabel("Frecuencia (Hz)");
    grafica.setYLabel("Amplitud (dB)");

    grafica.agregarCurva2D("DFT paralelizada", puntos, "blue");

    grafica.graficar("DFT_paralela.plt", "DFT paralelizada");

    return 0;
}
