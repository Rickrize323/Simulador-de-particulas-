#include "graficadora.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <cmath>

using namespace std;

// ---------------- Constructor / Destructor ----------------

Graficadora::Graficadora()
    : titulo("Grafica"),
      xlabel("x"), ylabel("y"), zlabel("z"),
      xmin(-1), xmax(1), ymin(-1), ymax(1),
      zmin(-1), zmax(1),
      autoRango(true), ejesCero(true),
      muestras(500), zoom(1.0), interactivo(false),
      pipeVivo(nullptr) {}

Graficadora::~Graficadora() {
    detenerVivo();
}

// ---------------- Configuracion ----------------

void Graficadora::setTitulo(const string& t) {
    titulo = t;
}

void Graficadora::setXLabel(const string& s) {
    xlabel = s;
}

void Graficadora::setYLabel(const string& s) {
    ylabel = s;
}

void Graficadora::setZLabel(const string& s) {
    zlabel = s;
}

void Graficadora::setRango2D(double x0, double x1,
                             double y0, double y1) {
    xmin = x0;
    xmax = x1;
    ymin = y0;
    ymax = y1;
    autoRango = false;
}

void Graficadora::setRango3D(double x0, double x1,
                             double y0, double y1,
                             double z0, double z1) {
    xmin = x0;
    xmax = x1;
    ymin = y0;
    ymax = y1;
    zmin = z0;
    zmax = z1;
    autoRango = false;
}

void Graficadora::setAutoRango(bool a) {
    autoRango = a;
}

void Graficadora::setEjesCero(bool a) {
    ejesCero = a;
}

void Graficadora::setMuestras(int n) {
    muestras = n;
}

void Graficadora::setZoom(double f) {
    if (f > 0) zoom = f;
}

void Graficadora::setInteractivo(bool a) {
    interactivo = a;
}

// ---------------- Agregar series ----------------

void Graficadora::agregarPuntos2D(
    const string& nombre,
    const vector<Punto2D>& pts,
    const string& color
) {
    Serie2D s;

    s.tipo = Serie2D::T_PUNTOS;
    s.nombre = nombre;
    s.color = color;
    s.datos = pts;

    series2D.push_back(s);
}

void Graficadora::agregarPuntos3D(
    const string& nombre,
    const vector<Punto3D>& pts,
    const string& color
) {
    Serie3D s;

    s.tipo = Serie3D::T_PUNTOS;
    s.nombre = nombre;
    s.color = color;
    s.datos = pts;

    series3D.push_back(s);
}

void Graficadora::agregarFuncionTexto2D(
    const string& nombre,
    const string& expresion,
    const string& color
) {
    Serie2D s;

    s.tipo = Serie2D::T_FUNCION_TEXTO;
    s.nombre = nombre;
    s.color = color;
    s.expresion = expresion;

    series2D.push_back(s);
}

void Graficadora::agregarFuncionTexto3D(
    const string& nombre,
    const string& expresion,
    const string& color
) {
    Serie3D s;

    s.tipo = Serie3D::T_FUNCION_TEXTO;
    s.nombre = nombre;
    s.color = color;
    s.expresion = expresion;

    series3D.push_back(s);
}

void Graficadora::agregarFuncion2D(
    const string& nombre,
    function<double(double)> f,
    double x0, double x1, int n,
    const string& color
) {
    Serie2D s;

    s.tipo = Serie2D::T_FUNCION_CALLABLE;
    s.nombre = nombre;
    s.color = color;

    if (n < 2) n = 2;

    for (int i = 0; i < n; ++i) {
        double x = x0 + (x1 - x0) * i / (n - 1);
        s.datos.push_back(Punto2D(x, f(x)));
    }

    series2D.push_back(s);
}

void Graficadora::agregarFuncion3D(
    const string& nombre,
    function<double(double, double)> f,
    double x0, double x1,
    double y0, double y1,
    int n,
    const string& color
) {
    Serie3D s;

    s.tipo = Serie3D::T_FUNCION_CALLABLE;
    s.nombre = nombre;
    s.color = color;

    if (n < 2) n = 2;

    s.nx = n;
    s.ny = n;

    for (int i = 0; i < n; ++i) {
        double x = x0 + (x1 - x0) * i / (n - 1);

        for (int j = 0; j < n; ++j) {
            double y = y0 + (y1 - y0) * j / (n - 1);

            s.datos.push_back(Punto3D(x, y, f(x, y)));
        }
    }

    series3D.push_back(s);
}

void Graficadora::limpiar2D() {
    series2D.clear();
}

void Graficadora::limpiar3D() {
    series3D.clear();
}

// ---------------- Rangos automaticos ----------------

void Graficadora::calcularRango2D() {
    bool primero = true;

    for (const auto& s : series2D) {
        for (const auto& p : s.datos) {

            if (primero) {
                xmin = xmax = p.x;
                ymin = ymax = p.y;
                primero = false;
            }
            else {
                if (p.x < xmin) xmin = p.x;
                if (p.x > xmax) xmax = p.x;
                if (p.y < ymin) ymin = p.y;
                if (p.y > ymax) ymax = p.y;
            }
        }
    }

    if (primero) {
        xmin = -10;
        xmax = 10;
        ymin = -10;
        ymax = 10;
    }
}

void Graficadora::calcularRango3D() {
    bool primero = true;

    for (const auto& s : series3D) {
        for (const auto& p : s.datos) {

            if (primero) {
                xmin = xmax = p.x;
                ymin = ymax = p.y;
                zmin = zmax = p.z;
                primero = false;
            }
            else {
                if (p.x < xmin) xmin = p.x;
                if (p.x > xmax) xmax = p.x;

                if (p.y < ymin) ymin = p.y;
                if (p.y > ymax) ymax = p.y;

                if (p.z < zmin) zmin = p.z;
                if (p.z > zmax) zmax = p.z;
            }
        }
    }

    if (primero) {
        xmin = -10;
        xmax = 10;
        ymin = -10;
        ymax = 10;
        zmin = -10;
        zmax = 10;
    }
}

// ---------------- Salida ----------------

void Graficadora::escribirPanel(
    ostream& sc,
    const string& baseDatos
) const {

    if (series2D.empty() && series3D.empty())
        return;

    const double margen = 0.05;

    // ===================== MODO 3D =====================

    if (hay3D()) {

        if (!series2D.empty())
            cerr << "Aviso: hay series 2D y 3D; se grafican solo las 3D.\n";

        if (autoRango)
            const_cast<Graficadora*>(this)->calcularRango3D();

        double mx = (xmax - xmin) * margen;
        double my = (ymax - ymin) * margen;
        double mz = (zmax - zmin) * margen;

        if (mx == 0) mx = 1.0;
        if (my == 0) my = 1.0;
        if (mz == 0) mz = 1.0;

        ostringstream splotCmd;

        for (size_t i = 0; i < series3D.size(); ++i) {

            const Serie3D& s = series3D[i];

            if (i > 0)
                splotCmd << ", ";

            if (s.tipo == Serie3D::T_FUNCION_TEXTO) {

                splotCmd << "(" << s.expresion << ")"
                         << " with lines lc rgb '" << s.color << "'"
                         << " title '" << s.nombre << "'";

            }
            else {

                string archivoSerie =
                    baseDatos + "_3d_" + to_string(i) + ".dat";

                ofstream f(archivoSerie.c_str());

                for (size_t k = 0; k < s.datos.size(); ++k) {

                    f << s.datos[k].x << " "
                      << s.datos[k].y << " "
                      << s.datos[k].z << "\n";

                    if (s.tipo == Serie3D::T_FUNCION_CALLABLE &&
                        s.ny > 0 && (k + 1) % s.ny == 0)
                        f << "\n";
                }

                f.close();

                splotCmd << "'" << archivoSerie << "' using 1:2:3";

                if (s.tipo == Serie3D::T_PUNTOS)
                    splotCmd << " with points pt 7 ps 1";
                else
                    splotCmd << " with lines lw 1";

                splotCmd << " lc rgb '" << s.color << "'"
                         << " title '" << s.nombre << "'";
            }
        }

        int m3 = (muestras > 60) ? 60 : muestras;

        if (m3 < 2) m3 = 2;

        double cx = (xmin + xmax) / 2;
        double hx = ((xmax - xmin) / 2 + mx) / zoom;

        double cy = (ymin + ymax) / 2;
        double hy = ((ymax - ymin) / 2 + my) / zoom;

        double cz = (zmin + zmax) / 2;
        double hz = ((zmax - zmin) / 2 + mz) / zoom;

        sc << "set size noratio\n";
        sc << "set title '" << titulo << "'\n";
        sc << "set xlabel '" << xlabel << "'\n";
        sc << "set ylabel '" << ylabel << "'\n";
        sc << "set zlabel '" << zlabel << "'\n";
        sc << "set grid\n";
        sc << "set key outside\n";
        sc << "set hidden3d\n";
        sc << "set samples " << m3 << "\n";
        sc << "set isosamples " << m3 << "\n";

        sc << "set xrange [" << cx - hx << ":" << cx + hx << "]\n";
        sc << "set yrange [" << cy - hy << ":" << cy + hy << "]\n";
        sc << "set zrange [" << cz - hz << ":" << cz + hz << "]\n";

        sc << "splot " << splotCmd.str() << "\n";

        return;
    }

    // ===================== MODO 2D =====================

    if (autoRango)
        const_cast<Graficadora*>(this)->calcularRango2D();

    double mx = (xmax - xmin) * margen;
    double my = (ymax - ymin) * margen;

    if (mx == 0) mx = 1.0;
    if (my == 0) my = 1.0;

    ostringstream plotCmd;

    bool primero = true;

    for (size_t i = 0; i < series2D.size(); ++i) {

        const Serie2D& s = series2D[i];

        if (!primero)
            plotCmd << ", ";

        primero = false;

        if (s.tipo == Serie2D::T_FUNCION_TEXTO) {

            plotCmd << "(" << s.expresion << ")"
                    << " with lines lw 2 lc rgb '" << s.color << "'"
                    << " title '" << s.nombre << "'";

        }
        else {

            string archivoSerie =
                baseDatos + "_2d_" + to_string(i) + ".dat";

            ofstream f(archivoSerie.c_str());

            for (const auto& p : s.datos)
                f << p.x << " " << p.y << "\n";

            f.close();

            plotCmd << "'" << archivoSerie << "' using 1:2";

            if (s.tipo == Serie2D::T_PUNTOS) {

                plotCmd << " with points pt 7 ps 1.3 lc rgb '"
                        << s.color << "'";

            }
            else if (s.tipo == Serie2D::T_AREA) {

                // rellenar hasta el limite inferior indicado

                plotCmd << " with filledcurves y="
                        << s.limiteInferior
                        << " fs pattern 6 lc rgb '"
                        << s.color << "'";

            }
            else {

                plotCmd << " with lines lw 2 lc rgb '"
                        << s.color << "'";
            }

            plotCmd << " title '" << s.nombre << "'";
        }
    }

    double cx = (xmin + xmax) / 2;
    double hx = ((xmax - xmin) / 2 + mx) / zoom;

    double cy = (ymin + ymax) / 2;
    double hy = ((ymax - ymin) / 2 + my) / zoom;

    sc << "set size noratio\n";
    sc << "unset hidden3d\n";
    sc << "set title '" << titulo << "'\n";
    sc << "set xlabel '" << xlabel << "'\n";
    sc << "set ylabel '" << ylabel << "'\n";
    sc << "set grid\n";
    sc << "set key outside\n";

    if (ejesCero) {
        sc << "set xzeroaxis lt -1 lw 1.5\n";
        sc << "set yzeroaxis lt -1 lw 1.5\n";
    }
    else {
        sc << "unset xzeroaxis\n";
        sc << "unset yzeroaxis\n";
    }

    sc << "set samples " << muestras << "\n";

    sc << "set xrange [" << cx - hx << ":" << cx + hx << "]\n";
    sc << "set yrange [" << cy - hy << ":" << cy + hy << "]\n";

    sc << "plot " << plotCmd.str() << "\n";
}

// ---------------- Script de panel ----------------

string Graficadora::scriptPanel(const string& baseDatos) const {

    ostringstream os;

    escribirPanel(os, baseDatos);

    return os.str();
}

// ---------------- Guardar script ----------------

void Graficadora::guardarScript(
    const string& archivo,
    const string& baseDatos
) const {

    if (series2D.empty() && series3D.empty())
        return;

    ofstream sc(archivo.c_str());

    if (interactivo) {
        sc << "set terminal wxt enhanced\n";
        sc << "set mouse\n";
    }

    escribirPanel(sc, baseDatos);
}

// ---------------- Ejecutar ----------------

void Graficadora::ejecutar(const string& archivo) const {

    string cmd = "gnuplot -persist " + archivo;

    system(cmd.c_str());
}

// ---------------- Graficar ----------------

void Graficadora::graficar(
    const string& archivo,
    const string& baseDatos
) const {

    guardarScript(archivo, baseDatos);

    ejecutar(archivo);
}

// ---------------- Modo en vivo (osciloscopio) ----------------

void Graficadora::iniciarVivo(const string& terminal) {
    if (pipeVivo) return; // ya esta corriendo

#ifdef _WIN32
    pipeVivo = _popen("gnuplot -persist", "w");
#else
    pipeVivo = popen("gnuplot -persist", "w");
#endif

    if (!pipeVivo) {
        cerr << "No se pudo iniciar gnuplot en modo vivo\n";
        return;
    }

    fprintf(pipeVivo, "set terminal %s enhanced\n", terminal.c_str());
}

void Graficadora::actualizarVivo(const string& baseDatos) {
    if (!pipeVivo) {
        cerr << "Modo vivo no iniciado; llama iniciarVivo() primero\n";
        return;
    }

    ostringstream script;
    escribirPanel(script, baseDatos);

    fputs(script.str().c_str(), pipeVivo);
    fflush(pipeVivo);
}

void Graficadora::detenerVivo() {
    if (pipeVivo) {
#ifdef _WIN32
        _pclose(pipeVivo);
#else
        pclose(pipeVivo);
#endif
        pipeVivo = nullptr;
    }
}

// ---------------- Curvas 2D ----------------

void Graficadora::agregarCurva2D(
    const string& nombre,
    const vector<Punto2D>& pts,
    const string& color,
    bool colorearArea,
    double limiteInferior
) {

    if (colorearArea && pts.size() >= 2) {

        Serie2D areaSerie;

        areaSerie.tipo = Serie2D::T_AREA;
        // areaSerie.nombre = nombre + " Area";
        areaSerie.color = color;

        // Guardar el limite inferior elegido
        areaSerie.limiteInferior = limiteInferior;

        // Construir el area cerrada hasta el limite indicado
        areaSerie.datos.push_back(
            Punto2D(pts.front().x, limiteInferior)
        );

        for (const auto& p : pts)
            areaSerie.datos.push_back(p);

        areaSerie.datos.push_back(
            Punto2D(pts.back().x, limiteInferior)
        );

        series2D.push_back(areaSerie);
    }

    // Dibujar la linea encima del area
    Serie2D s;

    s.tipo = Serie2D::T_FUNCION_CALLABLE;
    s.nombre = nombre;
    s.color = color;
    s.datos = pts;

    series2D.push_back(s);
}

// ---------------- Curvas 3D ----------------

void Graficadora::agregarCurva3D(
    const string& nombre,
    const vector<Punto3D>& pts,
    const string& color
) {

    Serie3D s;

    s.tipo = Serie3D::T_FUNCION_CALLABLE;
    s.nombre = nombre;
    s.color = color;
    s.datos = pts;

    series3D.push_back(s);
}