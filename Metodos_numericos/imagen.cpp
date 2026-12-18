#include "imagen.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
using namespace std;

// Recibe: nada
// Devuelve: objeto ImagenRGB vacío (ancho=0, alto=0)
// Uso: crear imagen antes de cargarla con cargar()
// Sintaxis: ImagenRGB img
ImagenRGB::ImagenRGB() : ancho(0), alto(0) {}

// Recibe: ancho a, alto h, valor de relleno (0=negro, 255=blanco)
// Devuelve: imagen en blanco del tamaño dado
// Uso: crear imagen vacía para pintar píxeles manualmente
// Sintaxis: ImagenRGB img(640, 480, 0)
ImagenRGB::ImagenRGB(int a, int h, unsigned char relleno)
    : ancho(a), alto(h), datos((size_t)a * h * 3, relleno) {}

// Recibe: nada
// Devuelve: true si la imagen no tiene datos válidos
// Sintaxis: img.vacia()
bool ImagenRGB::vacia() const { return ancho <= 0 || alto <= 0 || datos.empty(); }

// Recibe: ruta del archivo (png, jpg, bmp)
// Devuelve: true si se cargó bien, false si falló
// Uso: cargar imagen desde disco antes de procesarla
// Sintaxis: img.cargar("foto.png")
bool ImagenRGB::cargar(const string& archivo) {
    int canales;
    unsigned char* d = stbi_load(archivo.c_str(), &ancho, &alto, &canales, 3);
    if (!d) { ancho = alto = 0; datos.clear(); return false; }
    datos.assign(d, d + (size_t)ancho * alto * 3);
    stbi_image_free(d);
    return true;
}

// Recibe: ruta de salida (extensión determina formato: png, jpg, bmp)
// Devuelve: true si se guardó bien
// Uso: persistir imagen procesada en disco
// Sintaxis: img.guardar("resultado.png")
bool ImagenRGB::guardar(const string& archivo) const {
    if (vacia()) return false;
    size_t p = archivo.find_last_of('.');
    string ext = (p == string::npos) ? "png" : archivo.substr(p + 1);
    for (auto& ch : ext) ch = (char)tolower((unsigned char)ch);
    int ok;
    if (ext == "bmp")       ok = stbi_write_bmp(archivo.c_str(), ancho, alto, 3, datos.data());
    else if (ext == "jpg" || ext == "jpeg")
                            ok = stbi_write_jpg(archivo.c_str(), ancho, alto, 3, datos.data(), 95);
    else                    ok = stbi_write_png(archivo.c_str(), ancho, alto, 3, datos.data(), ancho * 3);
    return ok != 0;
}

// Recibe: nada (usa los datos internos)
// Devuelve: nueva ImagenRGB en escala de grises (ponderada: 0.299R + 0.587G + 0.114B)
// Uso: convertir imagen a grises para procesamiento
// Sintaxis: ImagenRGB gris = img.gris()
ImagenRGB ImagenRGB::gris() const {
    ImagenRGB g(ancho, alto);
    for (int i = 0; i < alto; i++)
        for (int j = 0; j < ancho; j++) {
            double v = 0.299 * at(i, j, 0) + 0.587 * at(i, j, 1) + 0.114 * at(i, j, 2);
            unsigned char u = (unsigned char)lround(v);
            g.at(i, j, 0) = g.at(i, j, 1) = g.at(i, j, 2) = u;
        }
    return g;
}

// Recibe: canal (0=R, 1=G, 2=B), porColumnas=false (recorre por filas)
// Devuelve: vector<double> con ancho*alto valores del canal
// Uso: extraer canal para aplicar DFT
// Sintaxis: vector<double> r = img.vectorizar(0)
vector<double> ImagenRGB::vectorizar(int canal, bool porColumnas) const {
    vector<double> v;
    v.reserve((size_t)ancho * alto);
    if (porColumnas) {
        for (int j = 0; j < ancho; j++)
            for (int i = 0; i < alto; i++) v.push_back(at(i, j, canal));
    } else {
        for (int i = 0; i < alto; i++)
            for (int j = 0; j < ancho; j++) v.push_back(at(i, j, canal));
    }
    return v;
}

// Recibe: vector v[] de valores procesados, canal destino, porColumnas
// Devuelve: nueva ImagenRGB con el canal reemplazado por v[]
// Uso: reconstruir imagen después de IDFT sobre un canal
// Sintaxis: ImagenRGB resultado = img.desvectorizar(v, 0)
ImagenRGB ImagenRGB::desvectorizar(const vector<double>& v, int canal, bool porColumnas) const {
    ImagenRGB img2 = *this;
    if (vacia() || canal < 0 || canal > 2) return img2;
    size_t k = 0;
    auto pon = [&](int i, int j) {
        if (k >= v.size()) return;
        double val = v[k++];
        if (val < 0) val = 0; if (val > 255) val = 255;
        img2.at(i, j, canal) = (unsigned char)lround(val);
    };
    if (porColumnas) {
        for (int j = 0; j < ancho; j++) for (int i = 0; i < alto; i++) pon(i, j);
    } else {
        for (int i = 0; i < alto; i++) for (int j = 0; j < ancho; j++) pon(i, j);
    }
    return img2;
}

// Recibe: vector v[], ancho, alto, porColumnas
// Devuelve: nueva ImagenRGB en grises construida desde el vector
// Uso: crear imagen desde vector de valores sin imagen base
// Sintaxis: ImagenRGB img = ImagenRGB::desdeVector(v, 640, 480)
ImagenRGB ImagenRGB::desdeVector(const vector<double>& v, int ancho, int alto, bool porColumnas) {
    ImagenRGB img(ancho, alto);
    size_t k = 0;
    auto pon = [&](int i, int j) {
        double val = (k < v.size()) ? v[k] : 0.0; k++;
        if (val < 0) val = 0; if (val > 255) val = 255;
        unsigned char u = (unsigned char)lround(val);
        img.at(i, j, 0) = img.at(i, j, 1) = img.at(i, j, 2) = u;
    };
    if (porColumnas) {
        for (int j = 0; j < ancho; j++) for (int i = 0; i < alto; i++) pon(i, j);
    } else {
        for (int i = 0; i < alto; i++) for (int j = 0; j < ancho; j++) pon(i, j);
    }
    return img;
}

// Recibe: nombre de archivo .dat, canal (0=R, 1=G, 2=B)
// Devuelve: true si se escribió bien
// Uso: interno — genera archivo de datos para gnuplot matrix with image
// Sintaxis: img.escribirMatrizCanal("canal.dat", 0)
bool ImagenRGB::escribirMatrizCanal(const string& archivo, int canal) const {
    ofstream out(archivo);
    if (!out) return false;
    for (int i = 0; i < alto; i++) {
        for (int j = 0; j < ancho; j++) out << (int)at(i, j, canal) << ' ';
        out << '\n';
    }
    return true;
}

// Recibe: nombre de archivo .dat
// Devuelve: true si se escribió bien
// Uso: interno — genera archivo con columnas x y R G B para gnuplot rgbimage
// Sintaxis: img.escribirPuntosRGB("rgb.dat")
bool ImagenRGB::escribirPuntosRGB(const string& archivo) const {
    ofstream out(archivo);
    if (!out) return false;
    for (int i = 0; i < alto; i++)
        for (int j = 0; j < ancho; j++)
            out << j << ' ' << i << ' ' << (int)at(i, j, 0) << ' '
                << (int)at(i, j, 1) << ' ' << (int)at(i, j, 2) << '\n';
    return true;
}

// Recibe: canal (-1=RGB completo, 0=R, 1=G, 2=B), título, archivo .gp, archivo .dat, interactivo
// Devuelve: true si se graficó bien
// Uso: visualizar un canal directamente abriendo gnuplot
// Sintaxis: img.graficarCanal(0, "Canal R", "canal.gp", "canal.dat", true)
bool ImagenRGB::graficarCanal(int canal, const string& titulo, const string& archivoGp,
                               const string& archivoDat, bool interactivo) const {
    if (vacia() || canal < -1 || canal > 2) return false;
    string t = titulo;
    if (t.empty()) t = (canal == -1) ? "Original" : string("Canal ") + "RGB"[canal];
    if (canal == -1) { if (!escribirPuntosRGB(archivoDat)) return false; }
    else             { if (!escribirMatrizCanal(archivoDat, canal)) return false; }
    ofstream gp(archivoGp);
    if (!gp) return false;
    if (interactivo) gp << "set terminal wxt size 900,700\nset mouse\n";
    gp << "set size ratio -1\n";
    gp << "set yrange [" << alto - 0.5 << ":-0.5]\n";
    gp << "set xrange [-0.5:" << ancho - 0.5 << "]\n";
    gp << "unset key\nset title '" << t << "'\n";
    if (canal == -1) {
        gp << "plot '" << archivoDat << "' using 1:2:3:4:5 with rgbimage\n";
    } else {
        const char* col[3] = { "red", "green", "blue" };
        gp << "set cbrange [0:255]\n";
        gp << "set palette defined (0 'black', 1 '" << col[canal] << "')\n";
        gp << "plot '" << archivoDat << "' matrix with image\n";
    }
    gp.close();
    system(("gnuplot -persist " + archivoGp).c_str());
    return true;
}

// Recibe: canal (-1=RGB, 0=R, 1=G, 2=B), archivo .dat, título
// Devuelve: string con script gnuplot listo para Multiplot
// Uso: agregar imagen como panel dentro de un Multiplot
// Sintaxis: img.scriptPanel(0, "canal_r.dat", "Canal R")
string ImagenRGB::scriptPanel(int canal, const string& archivoDat, const string& titulo) const {
    if (vacia() || canal < -1 || canal > 2) return "";
    const char* nombres[3] = { "R", "G", "B" };
    const char* colores[3] = { "red", "green", "blue" };
    string t = titulo;
    if (t.empty()) t = (canal == -1) ? "Original" : string("Canal ") + nombres[canal];
    bool ok = (canal == -1) ? escribirPuntosRGB(archivoDat) : escribirMatrizCanal(archivoDat, canal);
    if (!ok) return "";
    ostringstream s;
    s << "unset grid\nunset key\nunset xzeroaxis\nunset yzeroaxis\n";
    s << "unset hidden3d\nunset colorbox\nunset xlabel\nunset ylabel\n";
    s << "set size ratio -1\n";
    s << "set yrange [" << alto - 0.5 << ":-0.5]\n";
    s << "set xrange [-0.5:" << ancho - 0.5 << "]\n";
    s << "set title '" << t << "'\n";
    if (canal == -1) {
        s << "plot '" << archivoDat << "' using 1:2:3:4:5 with rgbimage\n";
    } else {
        s << "set cbrange [0:255]\n";
        s << "set palette defined (0 'black', 1 '" << colores[canal] << "')\n";
        s << "plot '" << archivoDat << "' matrix with image\n";
    }
    return s.str();
}