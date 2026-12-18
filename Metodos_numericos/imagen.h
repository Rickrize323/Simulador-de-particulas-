#pragma once
#include <string>
#include <vector>

// Imagen RGB de 8 bits. i = fila (0..alto-1), j = columna (0..ancho-1), c = canal (0=R,1=G,2=B)
class ImagenRGB {
public:
    int ancho, alto;
    std::vector<unsigned char> datos;   // alto*ancho*3, fila por fila

    ImagenRGB();
    ImagenRGB(int ancho, int alto, unsigned char relleno = 0);

    bool vacia() const;
    bool cargar(const std::string& archivo);          // jpg, png, bmp...
    bool guardar(const std::string& archivo) const;   // por extension: png, bmp, jpg

    unsigned char& at(int i, int j, int c)       { return datos[((size_t)i * ancho + j) * 3 + c]; }
    unsigned char  at(int i, int j, int c) const { return datos[((size_t)i * ancho + j) * 3 + c]; }

    ImagenRGB gris() const;   // escala de grises (R=G=B)

    // Imagen -> senal 1D de un canal. porColumnas=true recorre columna por columna.
    std::vector<double> vectorizar(int canal = 0, bool porColumnas = false) const;

    // Reemplaza el canal indicado con v (recortado a 0..255). Devuelve una copia; los otros canales quedan igual.
    ImagenRGB desvectorizar(const std::vector<double>& v, int canal, bool porColumnas = true) const;

    // Senal 1D -> imagen en grises (valores recortados a 0..255).
    static ImagenRGB desdeVector(const std::vector<double>& v, int ancho, int alto,
                                 bool porColumnas = false);

    // Archivos para gnuplot
    bool escribirMatrizCanal(const std::string& archivo, int canal) const;   // matrix with image
    bool escribirPuntosRGB(const std::string& archivo) const;                // j i R G B (rgbimage)
        // Grafica un canal (0=R, 1=G, 2=B) o la imagen original (canal = -1) con gnuplot
    bool graficarCanal(int canal, const std::string& titulo = "",
                       const std::string& archivoGp = "canal.gp",
                       const std::string& archivoDat = "canal.dat",
                       bool interactivo = true) const;

    // Comandos gnuplot de un canal (-1=original, 0=R, 1=G, 2=B) para un Multiplot
    std::string scriptPanel(int canal, const std::string& archivoDat,
                            const std::string& titulo = "") const;
};