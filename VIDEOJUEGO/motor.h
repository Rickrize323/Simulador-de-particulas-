#include<random>
#include<iostream>
#include<vector>
#include "Vector/Vector.h"

class ITEMS{

};
class nave {
    private:

    int radio = 10;
    bool cargado = true;
    int vmax = 100;
    int amax = 10;
    std::string nombre;
    Vector2D posicion;
    bool destruida = false;
    bool escombros = false;
    std::vector<ITEMS> inventario;

    public:


    bool avanzar(bool mover);
    void haceralgo(bool algo);
    void salir(bool fuera);
    void disparar(bool shoot);
    void abririnventario();
};

class planeta {
    private:

    int radio;
    unsigned int sprite; 
    std::string nombre;
    int temperatura;
    bool aliens;
    int px;
    int py;

    public:

    void generacion();
    void Entrar();
    void Loot();
    void ataque();

};

void haceralgo(bool algo) {
    if(algo){
        if(pow((nave.posicion.px + nave.radio) - (planeta.posicion.px + planeta.radio), 2) +pow((posicion.py + radio) - (planeta.posicion.px + planeta.radio), 2) <= 0 ){
    
        }else if(pow((nave.posicion.px + nave.radio) - (planeta.posicion.px + planeta.radio), 2 ) + pow((posicion.py + radio) - (planeta.posicion.px + planeta.radio), 2) <= 0 ){

        }else{
            abririnventario();
        }

    }

}