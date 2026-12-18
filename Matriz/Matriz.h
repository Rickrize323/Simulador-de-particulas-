
#pragma once

#include <vector>
#include <iostream>
#include <initializer_list>

class Matriz{

private:

    int renglones, columnas;
    std::vector<double> matriz;

public:

    // ==========================================
    // CONSTRUCTOR
    // ==========================================

    Matriz(int r, int c);
    Matriz(std::initializer_list<std::initializer_list<double>> datos);

    // ==========================================
    // SOBRECARGA DE OPERADORES
    // ==========================================

    Matriz operator+(const Matriz& m) const;
    Matriz operator-(const Matriz& m) const;

    Matriz operator*(const Matriz& m) const;
    Matriz operator*(double escalar) const;

    Matriz operator/(double escalar) const;

    // Asignacion matriz a matriz
    Matriz& operator=(const Matriz& m);

    // Asignacion mediante lista de inicializacion
    Matriz& operator=(std::initializer_list<std::initializer_list<double>> datos);

    friend Matriz operator*(double escalar, const Matriz& m);

    double& operator()(int i, int j);
    const double& operator()(int i, int j) const;

    // ==========================================
    // OPERACIONES MATRICIALES
    // ==========================================

    Matriz transpuesta() const;
    Matriz cofactores() const;
    Matriz adjunta() const;
    Matriz inversa() const;

    double determinante() const;

    // ==========================================
    // AUTOVALORES Y POLINOMIO CARACTERISTICO
    // ==========================================

    void coeficientes() const;
    void autovalores() const;

    // ==========================================
    // INFORMACIÓN
    // ==========================================

    int obtenerRenglones() const;
    int obtenerColumnas() const;

    void imprimir() const;

};
