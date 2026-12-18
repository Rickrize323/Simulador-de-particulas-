#include "Multiplot.h"
#include <fstream>
#include <cstdlib>
using namespace std;

// Recibe: filas f, columnas c del layout inicial
// Devuelve: objeto Multiplot configurado
// Uso: crear ventana con múltiples gráficas en cuadrícula
// Sintaxis: Multiplot mp(filas, cols)
Multiplot::Multiplot(int f, int c)
    : filas(f), cols(c), anchoPanel(600), altoPanel(500), interactivo(true) {}

// Recibe: título general de la ventana
// Sintaxis: mp.setTitulo(titulo)
void Multiplot::setTitulo(const string& t) { titulo = t; }

// Recibe: nuevo número de filas y columnas
// Sintaxis: mp.setLayout(filas, cols)
void Multiplot::setLayout(int f, int c) { filas = f; cols = c; }

// Recibe: ancho y alto en píxeles de cada panel individual
// Sintaxis: mp.setTamPanel(ancho, alto)
void Multiplot::setTamPanel(int a, int h) { anchoPanel = a; altoPanel = h; }

// Recibe: true = ventana interactiva wxt, false = sin terminal
// Sintaxis: mp.setInteractivo(true/false)
void Multiplot::setInteractivo(bool a) { interactivo = a; }

// Recibe: objeto Graficadora ya configurado, nombre base para archivos .dat
// Devuelve: nada (agrega panel a la lista interna)
// Uso: agregar cada gráfica individual antes de llamar graficar()
// Sintaxis: mp.agregarPanel(graficadora, "base_datos")
void Multiplot::agregarPanel(const Graficadora& grafica, const string& baseDatos) {
    paneles.emplace_back(grafica, baseDatos);
}

// Limpia todos los paneles agregados
// Sintaxis: mp.limpiar()
void Multiplot::limpiar() { paneles.clear(); }

// Recibe: nombre del archivo .plt a generar
// Devuelve: true si se escribió bien, false si no hay paneles o falla el archivo
// Uso: generar script sin ejecutarlo
// Sintaxis: mp.guardarScript("archivo.plt")
bool Multiplot::guardarScript(const string& archivo) const {
    int n = (int)paneles.size();
    if (n == 0) return false;

    int f = filas, c = cols;
    if (f <= 0 && c <= 0) { f = 1; c = n; }
    else if (c <= 0) c = (n + f - 1) / f;
    else if (f <= 0) f = (n + c - 1) / c;
    if (f * c < n) return false;

    ofstream gp(archivo.c_str());
    if (!gp) return false;

    if (interactivo) {
        gp << "set terminal wxt size "
           << anchoPanel * c << "," << altoPanel * f << " enhanced\n";
        gp << "set mouse\n";
    }

    gp << "set multiplot layout " << f << "," << c;
    if (!titulo.empty()) gp << " title '" << titulo << "'";
    gp << "\n\n";

    for (int k = 0; k < n; k++) {
        gp << "# Panel " << k + 1 << "\n";
        gp << paneles[k].grafica.scriptPanel(paneles[k].baseDatos);
        gp << "\n";
    }

    gp << "unset multiplot\n";
    gp.close();
    return true;
}

// Recibe: nombre del archivo .plt
// Uso: ejecutar script ya guardado
// Sintaxis: mp.ejecutar("archivo.plt")
void Multiplot::ejecutar(const string& archivo) const {
    system(("gnuplot -persist \"" + archivo + "\"").c_str());
}

// Recibe: nombre del archivo .plt
// Devuelve: true si todo salió bien
// Uso: guardar y ejecutar en un solo paso
// Sintaxis: mp.graficar("archivo.plt")
bool Multiplot::graficar(const string& archivo) const {
    if (!guardarScript(archivo)) return false;
    ejecutar(archivo);
    return true;
}