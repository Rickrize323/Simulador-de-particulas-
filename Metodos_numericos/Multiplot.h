#ifndef MULTIPLOT_H
#define MULTIPLOT_H

#include <string>
#include <vector>
#include "graficadora.h"

class Multiplot {

private:

    struct Panel {
        Graficadora grafica;
        std::string baseDatos;

        Panel(const Graficadora& g, const std::string& b)
            : grafica(g), baseDatos(b) {}
    };

    std::vector<Panel> paneles;

    std::string titulo;

    int filas;
    int cols;

    int anchoPanel;
    int altoPanel;

    bool interactivo;

public:

    Multiplot(int f = 0, int c = 0);

    // Configuracion
    void setTitulo(const std::string& t);
    void setLayout(int f, int c);
    void setTamPanel(int ancho, int alto);
    void setInteractivo(bool a);

    // Agregar una grafica
    void agregarPanel(
        const Graficadora& grafica,
        const std::string& baseDatos
    );

    // Limpiar
    void limpiar();

    // Salida
    bool guardarScript(
        const std::string& archivo = "multiplot.plt"
    ) const;

    void ejecutar(
        const std::string& archivo = "multiplot.plt"
    ) const;

    bool graficar(
        const std::string& archivo = "multiplot.plt"
    ) const;
};

#endif