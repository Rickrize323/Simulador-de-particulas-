
#include "Matriz.h"

#include <mdspan>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// ==========================================
// FUNCION AUXILIAR: DETERMINANTE
// ==========================================

namespace {

double calcularDeterminante(const vector<double>& datos, int n){

    if(n == 0) return 1.0;

    vector<double> copia = datos;

    using Extensiones = dextents<size_t, 2>;

    mdspan<double, Extensiones> M(copia.data(), n, n);

    double det = 1.0;
    int cambios = 0;

    for(int k = 0; k < n; k++){

        // Buscar pivote
        int pivote = k;

        for(int i = k + 1; i < n; i++){

            if(abs(M[i,k]) > abs(M[pivote,k])){
                pivote = i;
            }

        }

        // Matriz singular
        if(abs(M[pivote,k]) < 1e-12){
            return 0.0;
        }

        // Intercambiar renglones
        if(pivote != k){

            for(int j = 0; j < n; j++){
                swap(M[k,j], M[pivote,j]);
            }

            cambios++;
        }

        double diagonal = M[k,k];

        det *= diagonal;

        // Eliminacion gaussiana
        for(int i = k + 1; i < n; i++){

            double factor = M[i,k] / diagonal;

            for(int j = k + 1; j < n; j++){
                M[i,j] -= factor * M[k,j];
            }

        }

    }

    if(cambios % 2 != 0){
        det *= -1.0;
    }

    return det;
}

}

// ==========================================
// CONSTRUCTOR
// ==========================================

Matriz::Matriz(int r, int c)
    : renglones(r), columnas(c){

    if(r <= 0 || c <= 0){
        throw invalid_argument("Dimensiones invalidas");
    }

    matriz.resize(static_cast<size_t>(r) * c, 0.0);

}

// ==========================================
// CONSTRUCTOR CON LISTA DE INICIALIZACION
// ==========================================

Matriz::Matriz(initializer_list<initializer_list<double>> datos){

    if(datos.size() == 0 || datos.begin()->size() == 0){
        throw invalid_argument("La matriz no puede estar vacia");
    }

    renglones = static_cast<int>(datos.size());
    columnas = static_cast<int>(datos.begin()->size());

    matriz.reserve(static_cast<size_t>(renglones) * columnas);

    for(const auto& fila : datos){

        if(fila.size() != static_cast<size_t>(columnas)){
            throw invalid_argument("Las filas deben tener el mismo numero de columnas");
        }

        for(double valor : fila){
            matriz.push_back(valor);
        }

    }

}

// ==========================================
// ACCESO A ELEMENTOS CON mdspan
// ==========================================

double& Matriz::operator()(int i, int j){

    if(i < 0 || i >= renglones || j < 0 || j >= columnas){
        throw out_of_range("Indice fuera de rango");
    }

    using Extensiones = dextents<size_t, 2>;

    mdspan<double, Extensiones> M(matriz.data(), renglones, columnas);

    return M[i,j];
}

const double& Matriz::operator()(int i, int j) const{

    if(i < 0 || i >= renglones || j < 0 || j >= columnas){
        throw out_of_range("Indice fuera de rango");
    }

    using Extensiones = dextents<size_t, 2>;

    mdspan<const double, Extensiones> M(matriz.data(), renglones, columnas);

    return M[i,j];
}

// ==========================================
// SUMA
// ==========================================

Matriz Matriz::operator+(const Matriz& m) const{

    if(renglones != m.renglones || columnas != m.columnas){
        throw invalid_argument("Dimensiones incompatibles");
    }

    Matriz resultado(renglones, columnas);

    using Extensiones = dextents<size_t, 2>;

    mdspan<const double, Extensiones> A(matriz.data(), renglones, columnas);
    mdspan<const double, Extensiones> B(m.matriz.data(), m.renglones, m.columnas);
    mdspan<double, Extensiones> C(resultado.matriz.data(), renglones, columnas);

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            C[i,j] = A[i,j] + B[i,j];

        }
    }

    return resultado;
}

// ==========================================
// RESTA
// ==========================================

Matriz Matriz::operator-(const Matriz& m) const{

    if(renglones != m.renglones || columnas != m.columnas){
        throw invalid_argument("Dimensiones incompatibles");
    }

    Matriz resultado(renglones, columnas);

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            resultado(i,j) = (*this)(i,j) - m(i,j);

        }
    }

    return resultado;
}

// ==========================================
// SOBRECARGA DEL OPERADOR =
// MATRIZ A MATRIZ
// ==========================================

Matriz& Matriz::operator=(const Matriz& m){

    if(this == &m){
        return *this;
    }

    if(columnas != m.columnas || renglones != m.renglones){
        throw invalid_argument("No se puede igualar");
    }

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            (*this)(i,j) = m(i,j);

        }
    }

    return *this;
}

// ==========================================
// SOBRECARGA DEL OPERADOR =
// LISTA DE INICIALIZACION
// ==========================================

Matriz& Matriz::operator=(initializer_list<initializer_list<double>> datos){

    if(datos.size() == 0 || datos.begin()->size() == 0){
        throw invalid_argument("La matriz no puede estar vacia");
    }

    int nuevosRenglones = static_cast<int>(datos.size());
    int nuevasColumnas = static_cast<int>(datos.begin()->size());

    vector<double> nuevosDatos;
    nuevosDatos.reserve(static_cast<size_t>(nuevosRenglones) * nuevasColumnas);

    for(const auto& fila : datos){

        if(fila.size() != static_cast<size_t>(nuevasColumnas)){
            throw invalid_argument("Las filas deben tener el mismo numero de columnas");
        }

        for(double valor : fila){
            nuevosDatos.push_back(valor);
        }

    }

    matriz.swap(nuevosDatos);

    renglones = nuevosRenglones;
    columnas = nuevasColumnas;

    return *this;
}

// ==========================================
// MULTIPLICACION MATRICIAL
// ==========================================

Matriz Matriz::operator*(const Matriz& m) const{

    if(columnas != m.renglones){
        throw invalid_argument("Dimensiones incompatibles");
    }

    Matriz resultado(renglones, m.columnas);

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < m.columnas; j++){

            for(int k = 0; k < columnas; k++){

                resultado(i,j) += (*this)(i,k) * m(k,j);

            }

        }
    }

    return resultado;
}

// ==========================================
// MULTIPLICACION POR ESCALAR
// ==========================================

Matriz Matriz::operator*(double escalar) const{

    Matriz resultado(renglones, columnas);

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            resultado(i,j) = (*this)(i,j) * escalar;

        }
    }

    return resultado;
}

// ==========================================
// ESCALAR POR MATRIZ
// ==========================================

Matriz operator*(double escalar, const Matriz& m){

    return m * escalar;

}

// ==========================================
// DIVISION POR ESCALAR
// ==========================================

Matriz Matriz::operator/(double escalar) const{

    if(abs(escalar) < 1e-12){
        throw invalid_argument("Division entre cero");
    }

    return (*this) * (1.0 / escalar);

}

// ==========================================
// DETERMINANTE
// ==========================================

double Matriz::determinante() const{

    if(renglones != columnas){
        throw invalid_argument("La matriz debe ser cuadrada");
    }

    return calcularDeterminante(matriz, renglones);

}

// ==========================================
// MATRIZ DE COFACTORES
// ==========================================

Matriz Matriz::cofactores() const{

    if(renglones != columnas){
        throw invalid_argument("La matriz debe ser cuadrada");
    }

    Matriz resultado(renglones, columnas);

    int n = renglones;

    using Extensiones = dextents<size_t, 2>;

    mdspan<const double, Extensiones> M(matriz.data(), n, n);

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){

            vector<double> menor;
            menor.reserve(static_cast<size_t>(n-1) * (n-1));

            for(int f = 0; f < n; f++){
                for(int c = 0; c < n; c++){

                    if(f != i && c != j){
                        menor.push_back(M[f,c]);
                    }

                }
            }

            double signo = ((i+j) % 2 == 0) ? 1.0 : -1.0;

            resultado(i,j) = signo * calcularDeterminante(menor, n-1);

        }
    }

    return resultado;
}

// ==========================================
// MATRIZ ADJUNTA
// ==========================================

Matriz Matriz::adjunta() const{

    return cofactores().transpuesta();

}

// ==========================================
// MATRIZ TRANSPUESTA
// ==========================================

Matriz Matriz::transpuesta() const{

    Matriz resultado(columnas, renglones);

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            resultado(j,i) = (*this)(i,j);

        }
    }

    return resultado;
}

// ==========================================
// MATRIZ INVERSA
// ==========================================

Matriz Matriz::inversa() const{

    if(renglones != columnas){
        throw invalid_argument("La matriz debe ser cuadrada");
    }

    double det = determinante();

    if(abs(det) < 1e-12){
        throw runtime_error("La matriz no tiene inversa");
    }

    return adjunta() / det;

}

// ==========================================
// COEFICIENTES DEL POLINOMIO CARACTERISTICO
// METODO DE FADDEEV-LEVERRIER
// ==========================================

void Matriz::coeficientes() const{

    if(renglones != columnas){
        throw invalid_argument("La matriz debe ser cuadrada");
    }

    int n = renglones;

    // Matriz auxiliar B = identidad
    vector<vector<double>> B(n, vector<double>(n, 0.0));

    for(int i = 0; i < n; i++){
        B[i][i] = 1.0;
    }

    vector<double> coef;

    // Recurrencia de Faddeev-LeVerrier
    for(int k = 1; k <= n; k++){

        vector<vector<double>> AB(n, vector<double>(n, 0.0));

        // Multiplicacion A * B
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){

                for(int p = 0; p < n; p++){

                    AB[i][j] += (*this)(i,p) * B[p][j];

                }

            }
        }

        // Calcular la traza
        double traza = 0.0;

        for(int i = 0; i < n; i++){
            traza += AB[i][i];
        }

        // Coeficiente caracteristico
        double ck = -traza / k;

        coef.push_back(ck);

        // Actualizar B = AB + ck*I
        B = AB;

        for(int i = 0; i < n; i++){
            B[i][i] += ck;
        }

    }

    // Imprimir resultados
    cout << "\n====================================\n";
    cout << " POLINOMIO CARACTERISTICO\n";
    cout << "====================================\n";

    cout << setprecision(15);

    cout << "P(lambda) = ";

    // Primer termino: lambda^n
    cout << "lambda^" << n;

    for(int k = 1; k <= n; k++){

        double c = coef[k-1];
        int exponente = n-k;

        if(c >= 0){
            cout << " + ";
        }
        else{
            cout << " - ";
        }

        cout << abs(c);

        if(exponente > 1){
            cout << "lambda^" << exponente;
        }
        else if(exponente == 1){
            cout << "lambda";
        }

    }

    cout << "\n\nCoeficientes:\n";

    cout << "a0 = 1\n";

    for(int i = 0; i < n; i++){

        cout << "a" << i+1 << " = "
             << coef[i] << '\n';

    }

    cout << "====================================\n";

}

// ==========================================
// AUTOVALORES
// METODO DE JACOBI
// PARA MATRICES SIMETRICAS
// ==========================================

void Matriz::autovalores() const{

    if(renglones != columnas){
        throw invalid_argument("La matriz debe ser cuadrada");
    }

    int n = renglones;

    // Copiar matriz original
    vector<vector<double>> A(n, vector<double>(n));

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){

            A[i][j] = (*this)(i,j);

        }
    }

    // Comprobar simetria
    for(int i = 0; i < n; i++){
        for(int j = i+1; j < n; j++){

            if(abs(A[i][j] - A[j][i]) > 1e-12){
                throw invalid_argument(
                    "El metodo de Jacobi requiere una matriz simetrica"
                );
            }

        }
    }

    // Tolerancia numerica
    const double tolerancia = 1e-14;

    // Numero maximo de iteraciones
    const int maxIteraciones = 100 * n * n;

    // ======================================
    // ITERACIONES DE JACOBI
    // ======================================

    for(int iter = 0; iter < maxIteraciones; iter++){

        // Buscar el elemento fuera de la diagonal
        // con mayor valor absoluto

        int p = 0;
        int q = 0;

        double mayor = 0.0;

        for(int i = 0; i < n; i++){
            for(int j = i+1; j < n; j++){

                if(abs(A[i][j]) > mayor){

                    mayor = abs(A[i][j]);

                    p = i;
                    q = j;

                }

            }
        }

        // Comprobar convergencia
        if(mayor < tolerancia){
            break;
        }

        // Elemento que se desea eliminar
        double apq = A[p][q];

        // Calcular angulo de rotacion
        double tau = (A[q][q] - A[p][p]) / (2.0 * apq);

        double t;

        if(tau >= 0){
            t = 1.0 / (tau + sqrt(1.0 + tau*tau));
        }
        else{
            t = -1.0 / (-tau + sqrt(1.0 + tau*tau));
        }

        double c = 1.0 / sqrt(1.0 + t*t);
        double s = t * c;

        double app = A[p][p];
        double aqq = A[q][q];

        // Actualizar elementos de la matriz
        A[p][p] = app - t * apq;
        A[q][q] = aqq + t * apq;

        A[p][q] = 0.0;
        A[q][p] = 0.0;

        // Actualizar los demas elementos
        for(int k = 0; k < n; k++){

            if(k != p && k != q){

                double akp = A[k][p];
                double akq = A[k][q];

                A[k][p] = c * akp - s * akq;
                A[p][k] = A[k][p];

                A[k][q] = s * akp + c * akq;
                A[q][k] = A[k][q];

            }

        }

    }

    // ======================================
    // EXTRAER AUTOVALORES
    // ======================================

    vector<double> valores(n);

    for(int i = 0; i < n; i++){
        valores[i] = A[i][i];
    }

    // Ordenar de menor a mayor
    sort(valores.begin(), valores.end());

    // ======================================
    // IMPRIMIR RESULTADOS
    // ======================================

    cout << "\n====================================\n";
    cout << " AUTOVALORES\n";
    cout << "====================================\n";

    cout << setprecision(15);

    for(int i = 0; i < n; i++){

        cout << "lambda" << i+1 << " = "
             << valores[i] << '\n';

    }

    cout << "====================================\n";

}

// ==========================================
// INFORMACIÓN
// ==========================================

int Matriz::obtenerRenglones() const{
    return renglones;
}

int Matriz::obtenerColumnas() const{
    return columnas;
}

// ==========================================
// IMPRIMIR
// ==========================================

void Matriz::imprimir() const{

    for(int i = 0; i < renglones; i++){
        for(int j = 0; j < columnas; j++){

            cout << (*this)(i,j) << "\t";

        }

        cout << endl;
    }

}
