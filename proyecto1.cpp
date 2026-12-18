
#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <thread>
#include <string>

#define DR_MP3_IMPLEMENTATION
#include "Metodos_numericos/dr_mp3.h"

#include "Metodos_numericos/fourier.h"
#include "Metodos_numericos/graficadora.h"

using namespace std;
using namespace chrono;

//g++ -O3 -march=native -std=c++17 proyecto1.cpp Metodos_numericos/fourier.cpp Metodos_numericos/graficadora.cpp -o audio.exe && audio.exe

// ============================================================
// CONFIGURACION
// ============================================================

const int N = 2048;
const int HOP = 1024;
const double SEGUNDOS = 45.0;

const double PI = acos(-1.0);

// ============================================================
// DFT PARALELA CON THREAD
// Cada hilo calcula diferentes ventanas del audio.
// ============================================================

void dftParalela(
    const vector<double>& x,
    vector<double>& amplitud,
    const vector<double>& cosenos,
    const vector<double>& senos
) {

    int n = (int)x.size();

    amplitud.resize(n / 2 + 1);

    // Dividir el calculo entre los hilos
    unsigned int numHilos = thread::hardware_concurrency();

    if (numHilos == 0)
        numHilos = 4;

    numHilos = min(numHilos, (unsigned int)(n / 2 + 1));

    vector<thread> hilos;

    int total = n / 2 + 1;
    int bloque = (total + numHilos - 1) / numHilos;

    for (unsigned int h = 0; h < numHilos; h++) {

        int inicio = h * bloque;
        int fin = min(inicio + bloque, total);

        if (inicio >= fin)
            break;

        hilos.emplace_back([&, inicio, fin]() {

            for (int k = inicio; k < fin; k++) {

                double re = 0.0;
                double im = 0.0;

                int m = 0;

                for (int j = 0; j < n; j++) {

                    re += x[j] * cosenos[m];
                    im -= x[j] * senos[m];

                    m += k;

                    if (m >= n)
                        m -= n;
                }

                amplitud[k] = hypot(re, im);
            }

        });
    }

    for (auto& hilo : hilos)
        hilo.join();
}

// ============================================================
// CONSTRUIR VENTANA DE AUDIO
// Ventana Hann y completar con ceros.
// ============================================================

void construirVentana(
    const vector<double>& audio,
    vector<double>& bloque,
    const vector<double>& hann,
    int inicio
) {

    for (int i = 0; i < N; i++) {

        int indice = inicio + i;

        if (indice >= 0 && indice < (int)audio.size())
            bloque[i] = audio[indice] * hann[i];
        else
            bloque[i] = 0.0;
    }
}

// ============================================================
// MAIN
// ============================================================

int main() {

    cout << "========================================\n";
    cout << " DFT PARALELA VS FFT ORIGINAL\n";
    cout << "========================================\n";

    unsigned int numHilos = thread::hardware_concurrency();

    if (numHilos == 0)
        numHilos = 4;

    cout << "Hilos disponibles: " << numHilos << "\n";
    cout << "Ventana: " << N << " muestras\n";
    cout << "Salto: " << HOP << " muestras\n";


    // ========================================================
    // 1. CARGAR AUDIO
    // ========================================================

    cout << "\nCargando audio...\n";

    drmp3_config cfg;
    drmp3_uint64 frames = 0;

    float* buf = drmp3_open_file_and_read_pcm_frames_f32(
        "audio.mp3",
        &cfg,
        &frames,
        NULL
    );

    if (!buf) {
        cerr << "Error: no se pudo abrir audio.mp3\n";
        return 1;
    }

    int fs = (int)cfg.sampleRate;
    int canales = (int)cfg.channels;

    size_t total = (size_t)min(
        (double)frames,
        SEGUNDOS * fs
    );

    vector<double> audio(total);

    for (size_t i = 0; i < total; i++) {

        double suma = 0.0;

        for (int c = 0; c < canales; c++)
            suma += buf[i * canales + c];

        audio[i] = suma / canales;
    }

    drmp3_free(buf, NULL);

    cout << "Frecuencia: " << fs << " Hz\n";
    cout << "Canales: " << canales << "\n";
    cout << "Duracion: " << (double)total / fs << " segundos\n";

    if (total < N) {
        cerr << "Audio demasiado corto.\n";
        return 1;
    }


    // ========================================================
    // 2. PRECALCULAR TABLAS
    // ========================================================

    cout << "\nPreparando tablas...\n";

    vector<double> hann(N);
    vector<double> cosenos(N);
    vector<double> senos(N);

    for (int i = 0; i < N; i++) {

        hann[i] = 0.5 * (
            1.0 - cos(2.0 * PI * i / (N - 1))
        );

        cosenos[i] = cos(2.0 * PI * i / N);
        senos[i] = sin(2.0 * PI * i / N);
    }


    // ========================================================
    // 3. NUMERO DE VENTANAS
    // ========================================================

    int ventanas = (int)(
        (total + HOP - 1) / HOP
    );

    const int K = N / 2 + 1;

    cout << "Ventanas: " << ventanas << "\n";


    // ========================================================
    // 4. RESERVAR ESPECTROS
    // ========================================================

    vector<vector<double>> espectrosDFT(
        ventanas,
        vector<double>(K)
    );

    vector<vector<double>> espectrosFFT(
        ventanas,
        vector<double>(K)
    );


    // ========================================================
    // 5. DFT PARALELA
    // ========================================================

    cout << "\nCalculando DFT paralela...\n";

    auto inicioDFT = steady_clock::now();

    // Paralelizar las ventanas.
    // Cada hilo procesa una ventana y crea sus hilos internos
    // para calcular los coeficientes de esa ventana.

    unsigned int hilosVentanas = numHilos;

    vector<thread> trabajadores;

    int ventanasPorHilo =
        (ventanas + hilosVentanas - 1) / hilosVentanas;

    for (unsigned int h = 0; h < hilosVentanas; h++) {

        int inicio = h * ventanasPorHilo;
        int fin = min(inicio + ventanasPorHilo, ventanas);

        if (inicio >= fin)
            break;

        trabajadores.emplace_back([&, inicio, fin]() {

            for (int v = inicio; v < fin; v++) {

                vector<double> bloque(N);

                int posicion = v * HOP - N / 2;

                construirVentana(
                    audio,
                    bloque,
                    hann,
                    posicion
                );

                dftParalela(
                    bloque,
                    espectrosDFT[v],
                    cosenos,
                    senos
                );
            }
        });
    }

    for (auto& hilo : trabajadores)
        hilo.join();

    auto finDFT = steady_clock::now();

    double tiempoDFT = duration<double>(
        finDFT - inicioDFT
    ).count();

    cout << "DFT terminada.\n";
    cout << "Tiempo DFT: " << tiempoDFT << " segundos\n";


    // ========================================================
    // 6. FFT ORIGINAL SECUENCIAL
    // ========================================================

    cout << "\nCalculando FFT original...\n";

    auto inicioFFT = steady_clock::now();

    for (int v = 0; v < ventanas; v++) {

        vector<double> bloque(N);

        int posicion = v * HOP - N / 2;

        construirVentana(
            audio,
            bloque,
            hann,
            posicion
        );

        vector<complex<double>> F(N);

        for (int i = 0; i < N; i++)
            F[i] = complex<double>(bloque[i], 0.0);

        // FFT original de tu libreria
        fft(F);

        for (int k = 0; k < K; k++)
            espectrosFFT[v][k] = abs(F[k]);
    }

    auto finFFT = steady_clock::now();

    double tiempoFFT = duration<double>(
        finFFT - inicioFFT
    ).count();

    cout << "FFT terminada.\n";
    cout << "Tiempo FFT: " << tiempoFFT << " segundos\n";


    // ========================================================
    // 7. ESPECTROS PROMEDIO
    // ========================================================

    cout << "\nCalculando espectros promedio...\n";

    vector<double> promedioDFT(K, 0.0);
    vector<double> promedioFFT(K, 0.0);

    for (int v = 0; v < ventanas; v++) {

        for (int k = 0; k < K; k++) {

            promedioDFT[k] += espectrosDFT[v][k];
            promedioFFT[k] += espectrosFFT[v][k];
        }
    }


    // ========================================================
    // 8. PREPARAR PUNTOS PARA GRAFICAR
    // ========================================================

    vector<Graficadora::Punto2D> puntosDFT;
    vector<Graficadora::Punto2D> puntosFFT;

    puntosDFT.reserve(K);
    puntosFFT.reserve(K);

    for (int k = 0; k < K; k++) {

        double frecuencia = (double)k * fs / N;

        double dftDB = 20.0 * log10(
            promedioDFT[k] / ventanas + 1e-12
        );

        double fftDB = 20.0 * log10(
            promedioFFT[k] / ventanas + 1e-12
        );

        puntosDFT.emplace_back(frecuencia, dftDB);
        puntosFFT.emplace_back(frecuencia, fftDB);
    }


    // ========================================================
    // 9. RESULTADOS
    // ========================================================

    cout << "\n========================================\n";
    cout << " RESULTADOS\n";
    cout << "========================================\n";

    cout << "DFT paralela: " << tiempoDFT << " s\n";
    cout << "FFT original: " << tiempoFFT << " s\n";

    if (tiempoDFT < tiempoFFT) {

        cout << "DFT fue "
             << tiempoFFT / tiempoDFT
             << " veces mas rapida.\n";

    }
    else {

        cout << "FFT fue "
             << tiempoDFT / tiempoFFT
             << " veces mas rapida.\n";
    }

    cout << "========================================\n";


    // ========================================================
    // 10. GRAFICAR DFT
    // ========================================================

    cout << "\nGraficando DFT...\n";

    Graficadora graficaDFT;

    graficaDFT.setTitulo("Espectro promedio - DFT paralela");
    graficaDFT.setXLabel("Frecuencia (Hz)");
    graficaDFT.setYLabel("Amplitud (dB)");
    graficaDFT.setAutoRango(true);

    graficaDFT.agregarCurva2D(
        "DFT paralela",
        puntosDFT,
        "blue"
    );

    graficaDFT.graficar(
        "espectro_dft.plt",
        "espectro_dft"
    );


    // ========================================================
    // 11. GRAFICAR FFT
    // ========================================================

    cout << "\nGraficando FFT...\n";

    Graficadora graficaFFT;

    graficaFFT.setTitulo("Espectro promedio - FFT original");
    graficaFFT.setXLabel("Frecuencia (Hz)");
    graficaFFT.setYLabel("Amplitud (dB)");
    graficaFFT.setAutoRango(true);

    graficaFFT.agregarCurva2D(
        "FFT original",
        puntosFFT,
        "red"
    );

    graficaFFT.graficar(
        "espectro_fft.plt",
        "espectro_fft"
    );

    cout << "\nProceso terminado.\n";

    return 0;
}
