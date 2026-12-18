#include "Matriz/Matriz.h" 
#include "Particulas/Particula.h"
#include "Vector/Vector.h"
#include "Sistema/Sistema.h"
#include "Animacion/Animacion.h"
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

//g++ -std=c++23 mmm.cpp Particulas\Particula.cpp Matriz\Matriz.cpp Vector\Vector.cpp Sistema\Sistema.cpp EDO\EDO.cpp Animacion\Animacion.cpp -o mmm.exe -lsfml-graphics -lsfml-window -lsfml-system && mmm.exe

int main() {

    Vector3D pos1(0, 0, 0);
    Vector3D vel1(0, 0, 0);

    Vector3D pos2(149597870700, 0, 0);
    Vector3D vel2(0, 29789.11, 0);

    Vector3D pos3(179982270700, 0, 0);
    Vector3D vel3(0, 50807.40, 0);

    Vector3D pos4(-59837212345, 4564334, 124663);
    Vector3D vel4(323, 32323, 323);

    Particula    Sol(1.989e30, 6.96e8, pos1, vel1);
    Particula Tierra(5.972e29, 6378e3, pos2, vel2);
    Particula   Luna(7.349e22, 17374e2, pos3, vel3);
    Particula   Tomasa(7.349e20, 57374e2, pos4, vel4);

    Sistema SI(6.67430e-11);
    SI.agregarParticula(Sol);
    SI.agregarParticula(Tierra);
    SI.agregarParticula(Luna);
    SI.agregarParticula(Tomasa);

    double t0 = 0.0;
    double tf = 3 * 3.15e7;  
    double h  = 3600.0;   

    auto trayectoria = SI.simularG(t0, tf, h);

    cout << "Puntos calculados: " << trayectoria.size() << endl;

   std::vector<sf::Color> colores = {
      sf::Color(255, 220, 50),    // Sol: amarillo
      sf::Color(60, 140, 255),    // Tierra: azul
      sf::Color(200, 200, 200),    // Luna: gris claro
      sf::Color(139, 69, 19) 
   };

   animarSFML(trayectoria, SI.getCantidad(), config);

    return 0;
}