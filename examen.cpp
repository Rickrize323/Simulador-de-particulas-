#include "Matriz/Matriz.h"

using namespace std;

// g++ -std=c++23 examen.cpp Matriz\Matriz.cpp -o examen.exe && examen.exe

int main(){

    Matriz A = {
        {8,2,1},
        {2,7,1},
        {1,1,5}
    };

    Matriz x = {
        {220},
        {170},
        {120}
    };

    cout << "Matriz A:" << endl;
    A.imprimir();
    Matriz C = A.inversa();
    cout << endl << "Matriz Inversa:" << endl;
    C.imprimir();

    Matriz R = C * x; 

    cout << endl;
    cout << endl;
    cout << endl;

    cout << "Resultados:" <<endl;
    R.imprimir();



}