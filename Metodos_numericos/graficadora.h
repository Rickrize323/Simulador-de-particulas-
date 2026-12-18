#ifndef GRAFICADORA_H
#define GRAFICADORA_H

#include <string>
#include <vector>
#include <functional>
#include <ostream>
#include <cstdio>   // NUEVO: para FILE*

class Graficadora {
public:

    struct Punto2D {
        double x, y;
        Punto2D(double x_ = 0.0, double y_ = 0.0)
            : x(x_), y(y_) {}
    };

    struct Punto3D {
        double x, y, z;
        Punto3D(double x_ = 0.0, double y_ = 0.0, double z_ = 0.0)
            : x(x_), y(y_), z(z_) {}
    };

private:

    struct Serie2D {
        enum Tipo {
            T_PUNTOS,
            T_FUNCION_TEXTO,
            T_FUNCION_CALLABLE,
            T_AREA
        };

        Tipo tipo;
        std::string nombre;
        std::string color;
        std::vector<Punto2D> datos;
        std::string expresion;

        // Limite inferior del area
        double limiteInferior;

        Serie2D()
            : tipo(T_PUNTOS),
              color("blue"),
              limiteInferior(0.0) {}
    };

    struct Serie3D {
        enum Tipo {
            T_PUNTOS,
            T_FUNCION_TEXTO,
            T_FUNCION_CALLABLE
        };

        Tipo tipo;
        std::string nombre;
        std::string color;
        std::vector<Punto3D> datos;
        std::string expresion;

        int nx, ny;

        Serie3D()
            : tipo(T_PUNTOS),
              color("blue"),
              nx(0),
              ny(0) {}
    };

    std::vector<Serie2D> series2D;
    std::vector<Serie3D> series3D;

    std::string titulo;
    std::string xlabel;
    std::string ylabel;
    std::string zlabel;

    double xmin, xmax, ymin, ymax, zmin, zmax;

    bool autoRango;
    bool ejesCero;

    int muestras;
    double zoom;
    bool interactivo;

    FILE* pipeVivo;   // NUEVO: pipe a gnuplot para modo en vivo

    void calcularRango2D();
    void calcularRango3D();

    void escribirPanel(
        std::ostream& sc,
        const std::string& baseDatos
    ) const;

public:

    Graficadora();
    ~Graficadora();   // NUEVO: cierra el pipe si sigue abierto

    // ---------------- Configuracion ----------------

    void setTitulo(const std::string& t);
    void setXLabel(const std::string& s);
    void setYLabel(const std::string& s);
    void setZLabel(const std::string& s);

    void setRango2D(
        double x0, double x1,
        double y0, double y1
    );

    void setRango3D(
        double x0, double x1,
        double y0, double y1,
        double z0, double z1
    );

    void setAutoRango(bool a);
    void setEjesCero(bool a);
    void setMuestras(int n);
    void setZoom(double f);
    void setInteractivo(bool a);

    // ---------------- Multiplot ----------------

    std::string scriptPanel(
        const std::string& baseDatos
    ) const;

    // ---------------- Agregar series ----------------

    // Puntos 2D
    void agregarPuntos2D(
        const std::string& nombre,
        const std::vector<Punto2D>& pts,
        const std::string& color = "dark-green"
    );

    // Puntos 3D
    void agregarPuntos3D(
        const std::string& nombre,
        const std::vector<Punto3D>& pts,
        const std::string& color = "dark-green"
    );

    // Funcion como texto 2D
    void agregarFuncionTexto2D(
        const std::string& nombre,
        const std::string& expresion,
        const std::string& color = "blue"
    );

    // Funcion como texto 3D
    void agregarFuncionTexto3D(
        const std::string& nombre,
        const std::string& expresion,
        const std::string& color = "blue"
    );

    // Funcion callable 2D
    void agregarFuncion2D(
        const std::string& nombre,
        std::function<double(double)> f,
        double x0, double x1,
        int n = 500,
        const std::string& color = "blue"
    );

    // Funcion callable 3D
    void agregarFuncion3D(
        const std::string& nombre,
        std::function<double(double, double)> f,
        double x0, double x1,
        double y0, double y1,
        int n = 50,
        const std::string& color = "blue"
    );

    // Limpiar series
    void limpiar2D();
    void limpiar3D();

    bool hay3D() const {
        return !series3D.empty();
    }

    // ---------------- Salida ----------------

    void guardarScript(
        const std::string& archivo = "grafica.plt",
        const std::string& baseDatos = "grafica"
    ) const;

    void ejecutar(
        const std::string& archivo = "grafica.plt"
    ) const;

    void graficar(
        const std::string& archivo = "grafica.plt",
        const std::string& baseDatos = "grafica"
    ) const;

    // ---------------- Modo en vivo (osciloscopio) ----------------

    void iniciarVivo(const std::string& terminal = "wxt");
    void actualizarVivo(const std::string& baseDatos = "live");
    void detenerVivo();

    // ---------------- Curvas 2D ----------------

    // limiteInferior permite decidir hasta donde se rellena el area.
    // Por defecto es 0.0 para conservar el comportamiento anterior.

    void agregarCurva2D(
        const std::string& nombre,
        const std::vector<Punto2D>& pts,
        const std::string& color = "blue",
        bool colorearArea = false,
        double limiteInferior = 0.0
    );

    // Curvas 3D
    void agregarCurva3D(
        const std::string& nombre,
        const std::vector<Punto3D>& pts,
        const std::string& color = "blue"
    );
};

#endif