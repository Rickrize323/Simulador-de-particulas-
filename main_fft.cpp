
#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <chrono>
#include <algorithm>

#include "Metodos_numericos/fourier.h"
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
    // PREPARAR RESULTADOS
    // -------------------------------------------------

    const int K = N / 2 + 1;

    vector<double> espectroPromedio(K, 0.0);

    vector<complex<double>> transformada(N);

    int numeroVentanas = (audio.size() + HOP - 1) / HOP;

    // -------------------------------------------------
    // EJECUTAR FFT SECUENCIAL
    // -------------------------------------------------

    auto inicioTiempo = chrono::high_resolution_clock::now();

    for (int v = 0; v < numeroVentanas; v++)
    {
        construirVentana(audio, ventana, hann, v * HOP);

        // Convertir las muestras a numeros complejos
        for (int i = 0; i < N; i++)
            transformada[i] = complex<double>(ventana[i], 0.0);

        fft(transformada);

        for (int k = 0; k < K; k++)
            espectroPromedio[k] += abs(transformada[k]);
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

    cout << "\n============== FFT SECUENCIAL ==============\n";
    cout << "Ventanas procesadas: " << numeroVentanas << "\n";
    cout << "Tamano de ventana: " << N << "\n";
    cout << "Salto entre ventanas: " << HOP << "\n";
    cout << "Tiempo total: " << tiempo << " ms\n";
    cout << "============================================\n";

    // -------------------------------------------------
    // GRAFICAR
    // -------------------------------------------------

    Graficadora grafica;

    grafica.setTitulo("Espectro promedio - FFT secuencial");
    grafica.setXLabel("Frecuencia (Hz)");
    grafica.setYLabel("Amplitud (dB)");

    grafica.agregarCurva2D("FFT secuencial", puntos, "red");

    grafica.graficar("FFT_secuencial.plt", "FFT secuencial");

    return 0;
}
