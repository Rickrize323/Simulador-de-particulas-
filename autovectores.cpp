
#include "Matriz\Matriz.h"

// g++ -std=c++23 autovectores.cpp Matriz\Matriz.cpp -o autovectores.exe && autovectores.exe

int main(){

    Matriz n = {
        {8, 2, 1},
        {2, 7, 1},
        {1, 1, 5}
    };

    n.imprimir();

    n.coeficientes();

    n.autovalores();

    return 0;
}
