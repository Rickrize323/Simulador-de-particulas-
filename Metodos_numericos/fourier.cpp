
#include "fourier.h"
#include <algorithm>
#include <iostream>

using namespace std;

// Recibe: vector de N muestras reales x[], referencia a F[] donde se guardan los N coeficientes complejos
// Devuelve: nada (llena F por referencia)
// Uso: transformada completa para luego filtrar o reconstruir con idft
// Sintaxis: dft(x, F)
void dft(const vector<double>& x, vector<complex<double>>& F) {
    int N = (int)x.size();
    F.resize(N);
    const double PI2 = 2.0 * acos(-1.0);
    vector<double> c(N), s(N);

    for (int m = 0; m < N; m++) {
        double th = PI2 * m / N;
        c[m] = cos(th);
        s[m] = sin(th);
    }

    for (int k = 0; k < N; k++) {
        double re = 0.0, im = 0.0;
        size_t m = 0;

        for (int j = 0; j < N; j++) {
            re += x[j] * c[m];
            im -= x[j] * s[m];
            m += k;
            if (m >= (size_t)N) m -= N;
        }

        F[k] = { re, im };
    }
}

// Recibe: N coeficientes complejos F[], referencia a x[] donde se reconstruye la señal
// Devuelve: nada (llena x por referencia)
// Uso: reconstruir señal después de filtrar F[]
// Sintaxis: idft(F, x)
void idft(const vector<complex<double>>& F, vector<double>& x) {
    int N = (int)F.size();
    x.resize(N);
    const double PI2 = 2.0 * acos(-1.0);
    vector<double> c(N), s(N);

    for (int m = 0; m < N; m++) {
        double th = PI2 * m / N;
        c[m] = cos(th);
        s[m] = sin(th);
    }

    for (int n = 0; n < N; n++) {
        double re = 0.0;
        size_t m = 0;

        for (int k = 0; k < N; k++) {
            re += F[k].real() * c[m] - F[k].imag() * s[m];
            m += n;
            if (m >= (size_t)N) m -= N;
        }

        x[n] = re / N;
    }
}

// Recibe: vector de N muestras reales x[], entero K = cuántas amplitudes quieres (K <= N)
// Devuelve: vector de K amplitudes |F[k]| sin normalizar
// Uso: obtener espectro para graficar o analizar frecuencias dominantes
// Sintaxis: dftAmplitud(x, K)
vector<double> dftAmplitud(const vector<double>& x, int K) {
    vector<complex<double>> F;
    dft(x, F);

    if (K > (int)F.size()) K = (int)F.size();
    if (K < 0) K = 0;

    vector<double> A(K);

    for (int k = 0; k < K; k++)
        A[k] = abs(F[k]);

    return A;
}

// Recibe: vector de Punto2D (usa solo .y como muestras), referencia a F[]
// Devuelve: nada (llena F por referencia)
// Uso: transformada directa sobre muestreo ya graficable
// Sintaxis: dft(muestreo, F)
void dft(const vector<Graficadora::Punto2D>& pts, vector<complex<double>>& F) {
    vector<double> x;

    for (const auto& p : pts)
        x.push_back(p.y);

    dft(x, F);
}

// Recibe: vector de Punto2D (usa solo .y como muestras), entero K
// Devuelve: vector de K amplitudes
// Uso: espectro directo desde muestreo sin separar x e y
// Sintaxis: dftAmplitud(muestreo, K)
vector<double> dftAmplitud(const vector<Graficadora::Punto2D>& pts, int K) {
    vector<double> x;

    for (const auto& p : pts)
        x.push_back(p.y);

    return dftAmplitud(x, K);
}

// Recibe: vector de muestras x[], entero K = número de coeficientes a calcular
// Devuelve: estimación en segundos de cuánto tardará dftAmplitud(x, K)
// Uso: saber si vale la pena correr la DFT completa antes de lanzarla
// Sintaxis: estimarTiempoDFT(x, K)
double estimarTiempoDFT(const vector<double>& x, int K) {
    int Kp = K < 4 ? K : 4;

    if (Kp < 1) return 0.0;

    auto t0 = chrono::steady_clock::now();

    vector<double> tmp = dftAmplitud(x, Kp);

    double dt = chrono::duration<double>(
        chrono::steady_clock::now() - t0
    ).count();

    volatile double sink = tmp[0];
    (void)sink;

    return dt / Kp * K;
}

// Recibe: vector de N muestras reales x[], enteros kmin y kmax = intervalo de frecuencias que se conservará
// Devuelve: vector de N muestras reales con las frecuencias fuera del intervalo eliminadas
// Uso: filtrar una señal mediante DFT, anulando los coeficientes fuera de la banda seleccionada
// Sintaxis: filtrarFrecuencias(x, kmin, kmax)
vector<double> filtrarFrecuencias(const vector<double>& x, int kmin, int kmax) {

    int N = (int)x.size();

    if (N == 0) return {};

    vector<complex<double>> F;
    dft(x, F);

    // Limitar el intervalo de frecuencias
    if (kmin < 0) kmin = 0;
    if (kmax > N / 2) kmax = N / 2;

    // Eliminar frecuencias fuera del intervalo
    for (int k = 0; k < N; k++) {

        // Obtener índice de frecuencia equivalente positiva
        int frecuencia = min(k, N - k);

        if (frecuencia < kmin || frecuencia > kmax) {
            F[k] = complex<double>(0.0, 0.0);
        }
    }

    // Reconstruir señal mediante IDFT
    vector<double> reconstruida;
    idft(F, reconstruida);

    return reconstruida;
}

// Recibe: vector de Punto2D (usa .y como muestras y conserva .x), enteros kmin y kmax
// Devuelve: vector de Punto2D con la señal filtrada
// Uso: filtrar directamente datos preparados para graficar
// Sintaxis: filtrarFrecuencias(muestreo, kmin, kmax)
vector<Graficadora::Punto2D> filtrarFrecuencias(
    const vector<Graficadora::Punto2D>& pts,
    int kmin,
    int kmax
) {

    vector<double> x;
    x.reserve(pts.size());

    // Separar muestras
    for (const auto& p : pts) {
        x.push_back(p.y);
    }

    // Aplicar filtro
    vector<double> filtrada = filtrarFrecuencias(x, kmin, kmax);

    // Reconstruir puntos conservando coordenadas originales
    vector<Graficadora::Punto2D> resultado;
    resultado.reserve(pts.size());

    for (int i = 0; i < (int)pts.size(); i++) {
        resultado.push_back(
            Graficadora::Punto2D(pts[i].x, filtrada[i])
        );
    }

    return resultado;
}

// =====================================================================
// NUEVO: FFT (Cooley-Tukey radix-2) para filtrado de audio en tiempo real
// Requiere que N sea potencia de 2 (512, 1024, 2048... los tamaños de bloque tipicos para audio ya lo son)
// =====================================================================

// Recibe: vector de N complejos a[] (N potencia de 2), se modifica en sitio
// Devuelve: nada (deja la FFT de a[] en el mismo vector)
// Uso: transformada rapida, reemplaza a dft() para N potencia de 2
// Sintaxis: fft(a)
void fft(vector<complex<double>>& a) {
    int N = (int)a.size();
    if (N <= 1) return;

    if ((N & (N - 1)) != 0) {
        cerr << "fft: N debe ser potencia de 2 (recibido " << N << ")\n";
        return;
    }

    // Permutacion bit-reversal
    for (int i = 1, j = 0; i < N; i++) {
        int bit = N >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    // Mariposas (butterflies)
    for (int len = 2; len <= N; len <<= 1) {
        double ang = -2 * acos(-1.0) / len;
        complex<double> wlen(cos(ang), sin(ang));

        for (int i = 0; i < N; i += len) {
            complex<double> w(1.0, 0.0);

            for (int j = 0; j < len / 2; j++) {
                complex<double> u = a[i + j];
                complex<double> v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
}

// Recibe: vector de N complejos a[] (N potencia de 2), se modifica en sitio
// Devuelve: nada (deja la IFFT de a[] en el mismo vector, ya normalizada)
// Uso: inversa rapida para reconstruir despues de modificar bins
// Sintaxis: ifft(a)
void ifft(vector<complex<double>>& a) {
    int N = (int)a.size();
    if (N <= 1) return;

    // Truco estandar: conjugar, aplicar fft normal, conjugar y normalizar
    for (auto& v : a) v = conj(v);

    fft(a);

    for (auto& v : a) v = conj(v) / (double)N;
}

// Recibe: vector de N muestras reales x[] (N potencia de 2), enteros kmin y kmax
// Devuelve: vector de N muestras reales filtradas
// Uso: version rapida de filtrarFrecuencias(), pensada para bloques de audio en tiempo real
// Sintaxis: filtrarFrecuenciasFFT(x, kmin, kmax)
vector<double> filtrarFrecuenciasFFT(const vector<double>& x, int kmin, int kmax) {

    int N = (int)x.size();
    if (N == 0) return {};

    if ((N & (N - 1)) != 0) {
        cerr << "filtrarFrecuenciasFFT: N debe ser potencia de 2 (recibido " << N << ")\n";
        return x;
    }

    vector<complex<double>> F(N);
    for (int i = 0; i < N; i++)
        F[i] = complex<double>(x[i], 0.0);

    fft(F);

    if (kmin < 0) kmin = 0;
    if (kmax > N / 2) kmax = N / 2;

    for (int k = 0; k < N; k++) {
        int frecuencia = min(k, N - k);
        if (frecuencia < kmin || frecuencia > kmax)
            F[k] = complex<double>(0.0, 0.0);
    }

    ifft(F);

    vector<double> reconstruida(N);
    for (int i = 0; i < N; i++)
        reconstruida[i] = F[i].real();

    return reconstruida;
}

// Recibe: vector de muestras x[] (N potencia de 2)
// Devuelve: tiempo en segundos que tarda filtrarFrecuenciasFFT sobre ese bloque
// Uso: comparar contra estimarTiempoDFT para confirmar que cabe en el presupuesto de tiempo real
// Sintaxis: estimarTiempoFFT(x)
double estimarTiempoFFT(const vector<double>& x) {
    auto t0 = chrono::steady_clock::now();

    vector<double> tmp = filtrarFrecuenciasFFT(x, 0, (int)x.size() / 2);

    double dt = chrono::duration<double>(
        chrono::steady_clock::now() - t0
    ).count();

    volatile double sink = tmp.empty() ? 0.0 : tmp[0];
    (void)sink;

    return dt;
}
